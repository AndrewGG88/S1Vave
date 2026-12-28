/* SPDX-License-Identifier: GPL-3.0-only */
/* S1Vave's platform (Dinghy's): everything an FM-1 firmware needs before it can be fun, taken unchanged from
 * SLOOP / Felucca / sloopDX and wired up here. You should not need to touch this file.
 *
 *   boot + boot guard   a firmware that crashes at boot falls back to the USB rescue, then to the ROM
 *   USB rescue          OCT- held at power-on: no audio, only the updater (the web installer still works)
 *   updater             the M-UPGRADE SysEx path: the web installer / the hub can always reach the FM-1
 *   USB-MIDI            in and out (midi_get, midi_send)
 *   USB audio           the output as a class-compliant 16-bit stereo input, 44.1 or 48 kHz
 *   keys, knobs, LEDs   fm1_in.notes / buttons, fm1_input_edges, fm1_enc_take, fm1_led_key (hal/fm1_input.h)
 *   screen              240 x 240, lcd_fill, draw_text_box with FONT_S (16 px) / FONT_L (32 px) (gfx.c)
 *   settings            one 4 KiB flash sector with a CRC (settings_load / settings_save)
 *   crash screen        the PC of a fault, then a reboot
 *
 * The app (s1vave.c) includes this file first and supplies:
 *   static void app_audio(int32_t *out, uint32_t n)   audio ISR: n stereo frames, L R L R, Q15 (+-32767), out is zero
 *   static void app_main(void)                        never returns; calls platform_poll() often (every few ms)
 */
/* the panel by name: buttons (fm1_in.buttons, fm1_input_edges, fm1_led_key: bit / id), the encoders
 * (fm1_enc_take); the 27 note keys are fm1_in.notes bit 0 (F3) .. 26 (G5), LED id 14 + key */
/* FM-1 Big Screen (MIT, github.com/pfkellogg/fm1-big-screen): the screen over USB SysEx, only while the app asks */
#include <stdint.h>
#ifndef FM1_BIG_SCREEN
#if defined(BOARD_SMK37) && BOARD_SMK37
#define FM1_BIG_SCREEN 0                        /* (the FM-1's own keys and lights: not on the SMK-37) */
#else
#define FM1_BIG_SCREEN 1
#endif
#endif
#if FM1_BIG_SCREEN
#ifndef SXQ
#define SXQ 256u
#endif
#define FM1BS_MASTER 1
#define FM1BS_GLOW(c) (fm1_led_dim[c])
#include <stdint.h>
#define FM1BS_HELD 1
static volatile uint8_t fm1bs_held_raw[16];   /* the app's presses, per column (fm1bs_mirror.c) */
#define FM1BS_PIC 1   /* the screen's brightness, by the picture (fm1bs_panel.c) */
#define FM1BS_BUFFER 3072u
#define FM1BS_NAME "S1VAVE 3.0"
static void fm1bs_service(void);   /* fm1bs_mirror.c */
static void fm1bs_redraw(void);   /* the whole screen again: at the end of this file */
static int32_t fm1bs_master = -1, fm1bs_master_pot = -1;   /* Big Knobs' MASTER (fm1bs_panel.c) */
#endif
#ifndef BOARD_SMK37
#define BOARD_SMK37 0                           /* 1: the M-Vave SMK-37 (tools/build.py BOARD=smk37; hal/fm1_cc.h) */
#endif
#if BOARD_SMK37
/* the M-Vave SMK-37 (SMK37.md): the FM-1's buttons on the SMK buttons that mean the same (the fm1-to-smk37 kit's
 * printed-name map: PATCH = HOME, PARA = EDIT, CHORD = ENV, NOTE REPEAT = LFO, SCALE = SEL, GLOBE = GLO, BT = SAVE),
 * the four extras; K1 is the MASTER pot (hal/smk_input.h), K2 SELECT, K3 ALGORITHM, K4 PRESETS, K5..K8 KNOB 1..4.
 * The note keys have no LEDs here (the pads show the steps): KEY_LED ids are past the button LEDs and do nothing */
enum { BTN_KNOB_BANK = 0, BTN_FADER_BANK = 1, BTN_LEFT = 2, BTN_RIGHT = 3, BTN_OCT_DOWN = 4, BTN_OCT_UP = 5,
       BTN_ARP = 6, BTN_LFO = 7, BTN_SEL = 8, BTN_ENV = 9, BTN_GLO = 10, BTN_SAVE = 11, BTN_HOME = 12, BTN_EDIT = 13,
       BTN_FX = 14, BTN_SEQ = 15, BTN_PLAY = 16, BTN_REC = 17 };
enum { ENC_MASTER = 0, ENC_SELECT = 1, ENC_ALGORITHM = 2, ENC_PRESETS = 3, ENC_KNOB1 = 4, ENC_KNOB2 = 5, ENC_KNOB3 = 6,
       ENC_KNOB4 = 7 };
#define KEY_LED(k) (32u + (k))
#else
enum { BTN_OCT_DOWN = 0, BTN_OCT_UP = 1, BTN_FX = 2, BTN_SEL = 3, BTN_ENV = 4, BTN_LFO = 5, BTN_EDIT = 6,
       BTN_GLO = 7, BTN_HOME = 8, BTN_SAVE = 9, BTN_ARP = 10, BTN_SEQ = 11, BTN_PLAY = 12, BTN_REC = 13 };
enum { ENC_SELECT = 0, ENC_ALGORITHM = 1, ENC_KNOB1 = 2, ENC_KNOB2 = 3, ENC_KNOB3 = 4, ENC_KNOB4 = 5, ENC_PRESETS = 6 };
#define KEY_LED(k) (14u + (k))
#endif

#ifdef OBV_HOST
#include "../../tests/host.c"                  /* on a computer: a fake FM-1 (tests/host.c) */
#else
#include <stdint.h>
#include "fm1_time.h"
#include "fm1_sys.h"
#include "fm1_irq.h"
#include "fm1_guard.h"
#include "fm1_power.h"
#include "fm1_dual.h"
int s2_core1_start(uint32_t power_ok, uint32_t early);
#if BOARD_SMK37
#include "smk_input.h"                          /* keys with velocity, buttons, 8 encoders, LEDs, pads, faders, wheels */
static void fm1_led_key_glow(uint32_t id, int on) { (void)id; (void)on; }   /* (no key LEDs: the pads glow) */
#else
#define FM1_SETTLE_US 100u                      /* the boot scan (OCT- for the rescue): 10 us read no key on an FM-1, the tick waits 100 too */
#include "fm1_input.h"
static void fm1_led_key_glow(uint32_t id, int on)   /* as fm1_led_key, the dim layer (~1/24): "there is something here" */
{
    uint32_t p, r;
    for (p = 0; p < FM1_NCOL; p++)
        for (r = 1; r < 5u; r++)
            if (FM1_KEYMAP[r][p] == (int8_t)id) {
                if (on) fm1_led_dim[p] |= (uint8_t)(1u << r);
                else fm1_led_dim[p] &= (uint8_t)~(1u << r);
            }
}
#endif
#include "fm1_timer.h"
#include "fm1_lcd_hw.h"
#include "fm1_audio.h"
#if !BOARD_SMK37
#include "fm1_adc.h"                            /* (SMK: smk_input.h stands in, MASTER = K1) */
#if FM1_BIG_SCREEN
/* Big Knobs: MASTER set from the app (fm1bs_mirror.c) until the real knob moves */
static int32_t fm1bs_adc_read(uint32_t ch)
{
    int32_t v = fm1_adc_read(ch);
    if (ch != FM1_ADC_MASTER || fm1bs_master < 0 || v < 0)
        return v;
    if (fm1bs_master_pot < 0)
        fm1bs_master_pot = v;
    else if (v > fm1bs_master_pot + 24 || v < fm1bs_master_pot - 24) {
        fm1bs_master = -1;
        return v;
    }
    return fm1bs_master;
}
#define fm1_adc_read fm1bs_adc_read
#endif
#endif
#include "bootguard.h"

#ifndef APP_NAME
#define APP_NAME "S1VAVE"
#endif
#ifndef FELUCCA_ID
#if BOARD_SMK37
#define FELUCCA_ID SMK_MODEL "_950"             /* SMK-37 Pro_95N (Elite, MKE-P37: SMK_MODEL), tools/build.py */
#else
#define FELUCCA_ID "FM-1_950"                   /* package identity: 95N = S1Vave build N (tools/build.py) */
#endif
#endif
#ifndef APP_VER
#define APP_VER "3.0"
#endif

bootguard_t bootguard __attribute__((section(".noinit")));
static volatile uint32_t fm1_ms;                /* milliseconds since power-on (TIMER5) */

#define RING_PUBLISH() __asm__ volatile("" ::: "memory")
#include "libc.c"
#include "lcd.c"
#define CV_MAX (240u * 120u)                    /* the biggest strip drawn at once (S1Vave: the knob page) */
#include "gfx.c"

#define FS 44100u                               /* the sample rate */
#define HALF_FRAMES 256u                        /* I2S half buffer: 5.8 ms (as sloopDX: the USB audio band is set for it) */
#define HALF_WORDS (HALF_FRAMES * 2u)
#define FELUCCA_OTA 1
#define FELUCCA_CDC 0
#ifndef FELUCCA_UAC
#define FELUCCA_UAC 1                           /* USB audio to the computer (-DFELUCCA_UAC=0: MIDI only, as zp12) */
#endif
#define FELUCCA_UART (!BOARD_SMK37)             /* the FM-1's TRS MIDI IN (SMK-37: none, PH8 is a key-matrix row) */
#if BOARD_SMK37 && FELUCCA_UART
#error "BOARD_SMK37: no UART MIDI IN (RX on PH8, a key-matrix row on the SMK)"
#endif
#include "usb.c"
#if FELUCCA_UART
#include "midi_uart.c"                          /* (sloopDX's, after Felucca Salt: the ring read by content) */
#endif
#if FELUCCA_UAC
#define UAC_ONLY(x) x
#else
#define UAC_ONLY(x) ((void)0)
#endif
#if FELUCCA_UAC_OUT
#define UAC_OUT_ONLY(x) x
#else
#define UAC_OUT_ONLY(x) ((void)0)
#endif

/* ---- flash: read anywhere; erase / program only the update's staging area and the settings sector */
#if BOARD_SMK37
#include "smk_store.h"                          /* the SMK-37 layout: settings, patterns, owner tag in the store window */
#else
#define SETTINGS_AT 0x000FC000u                 /* one 4 KiB sector of Felucca's globals area */
#define SETTINGS_MAX (4096u - 12u)              /* the sector minus the header (S1Vave keeps 32 programs in it) */
#define BLOBS_AT 0x000F4000u                    /* S1Vave's sequencer patterns: 8 sectors below the settings, free on the FM-1 */
#define NBLOB 8u
#define PSECT_AT 0x00097000u                    /* legacy 99-program sectors (read-only migration) */
#define NPSECT 3u
#define WSECT_AT 0x0009A000u                    /* legacy draw/chop sector (read-only migration) */
#define BSECT_AT 0x000A0000u                    /* 128 unified programs: 8 bank sectors (16 presets each, 0xA0000..0xA7FFF) */
#define NBANK 8u
#define FL_RANGE_OK(off, n) (FL_IN(off, n, FL_OTA_LO, FL_OTA_HI) || FL_IN(off, n, SETTINGS_AT, SETTINGS_AT + 0x1000u) || \
                             FL_IN(off, n, BLOBS_AT, BLOBS_AT + NBLOB * 0x1000u) || FL_IN(off, n, PSECT_AT, PSECT_AT + NPSECT * 0x1000u) || \
                             FL_IN(off, n, WSECT_AT, WSECT_AT + 0x1000u) || FL_IN(off, n, BSECT_AT, BSECT_AT + NBANK * 0x1000u))
#endif
#include "fm1_flash.h"
static uint8_t flash_ok;
static uint32_t flash_id;                        /* the JEDEC id, shown when a save cannot use the flash */
static uint8_t flash_known;                      /* the id was in the accepted list */
static int st_read(uint32_t off, void *dst, uint32_t n)
{
    uint8_t *d = dst;
    while (n) {
        uint32_t k = n > 256u ? 256u : n, f = irq_save();
        int rc = FL_FAR(fl_read_ram)(off, d, k);
        irq_restore(f);
        if (rc)
            return rc;
        off += k;
        d += k;
        n -= k;
    }
    return 0;
}

/* ---- Bluetooth MIDI (fm1-kit firmware/fk_ble): standalone BLE stack, priority 2 (below audio 3 and TIMER5 4).
 * The FM-1 is a BLE-MIDI peripheral named APP_NAME XXXX. */
#ifndef FK_BLE
#define FK_BLE (!BOARD_SMK37)
#endif
#if FK_BLE
#ifndef FK_BLE_NAME
#define FK_BLE_NAME APP_NAME
#endif
#define FELUCCA_BLE_BOND 1
#include "fk_ble_uid.h"
#include "fk_ble.c"
static volatile uint8_t fk_bond_new;
static uint8_t fk_bond_rand[8], fk_bond_ltk[16];
static uint16_t fk_bond_ediv;
static void ble_app_bond(const uint8_t rand[8], uint16_t ediv, const uint8_t ltk[16])
{
    memcpy(fk_bond_rand, rand, 8u);
    fk_bond_ediv = ediv;
    memcpy(fk_bond_ltk, ltk, 16u);
    RING_PUBLISH();
    fk_bond_new = 1u;
}
static void ble_app_peer_id(const uint8_t irk[16], const uint8_t addr[6], uint8_t addr_rand)
{
    (void)irk; (void)addr; (void)addr_rand;
}
static void fk_ble_load_bond(const uint8_t rand[8], uint16_t ediv, const uint8_t ltk[16])
{
    ble_host_set_key(rand, ediv, ltk);
}
static int fk_ble_take_bond(uint8_t rand[8], uint16_t *ediv, uint8_t ltk[16])
{
    if (!fk_bond_new) return 0;
    fk_bond_new = 0u;
    RING_PUBLISH();
    memcpy(rand, fk_bond_rand, 8u);
    *ediv = fk_bond_ediv;
    memcpy(ltk, fk_bond_ltk, 16u);
    return 1;
}
#define FK_BLE_QUIET() fk_ble_quiet()
#else
#define FK_BLE_QUIET() 0
static inline void fk_ble_load_bond(const uint8_t rand[8], uint16_t ediv, const uint8_t ltk[16]) { (void)rand; (void)ediv; (void)ltk; }
static inline int fk_ble_take_bond(uint8_t rand[8], uint16_t *ediv, uint8_t ltk[16]) { (void)rand; (void)ediv; (void)ltk; return 0; }
#endif

static uint8_t recovery_active;
#if BOARD_SMK37
#define OTA_IDENTITY (recovery_active ? SMK_MODEL "_000" : FELUCCA_ID)
#else
#define OTA_IDENTITY (recovery_active ? "FM-1_000" : FELUCCA_ID)
#endif
#include "ota.c"
static void recovery_poll(void);
static uint32_t ota_now_ms(void) { return fm1_ms; }
static void ota_idle(void)
{
    fm1_wdt_feed();
    if (recovery_active) recovery_poll();
}
static int ota_in_area(uint32_t off, uint32_t n) { return FL_IN(off, n, OTA_AREA, OTA_AREA + OTA_AREA_LEN); }
static int ota_erase(uint32_t off)
{
    uint32_t took;
    if (!ota_in_area(off, 0x1000u) || (off & 0xFFFu))
        return -8;
    return fl_erase4k(off, &took);
}
static int ota_prog(uint32_t off, const void *p, uint32_t n)
{
    if (!ota_in_area(off, n))
        return -8;
    return fl_write(off, p, n);
}
static int ota_fread(uint32_t off, void *p, uint32_t n) { return st_read(off, p, n); }
static void ota_show(uint32_t step, int32_t code)
{
#if BOARD_SMK37   /* step 5 stays on screen while the loader writes the flash: say so */
    static const char *const STEP[] = {"", "PACKAGE", "CHECK HEAD", "LOADER", "CONFIRM", "UPDATING..."};
#else
    static const char *const STEP[] = {"", "PACKAGE", "CHECK HEAD", "LOADER", "CONFIRM", "RESTART"};
#endif
    if (recovery_active) return;
    lcd_fill(0, 0, 240, 240, C_BLACK);
    draw_text_box(0, 92, 240, &FONT_S, "UPDATE", C_WHITE, 1);
    if (step < 9u)
        draw_text_box(0, 124, 240, &FONT_S, STEP[step < 6u ? step : 0], C_WHITE, 1);
    else
        draw_text_box(0, 124, 240, &FONT_S, code == 1 ? "DRY RUN OK" : "FAILED", C_WHITE, 1);
}
static void ota_commit(const uint8_t *parm)
{
    bootguard_clear(&bootguard);
    usb_detach();
    fm1_delay_ms(30);
    fm1_enter_update(parm);
}
#include "recovery.c"

/* ---- settings: [magic][length][crc32] then the bytes; settings_save erases the sector (~50 ms with
 * the interrupts off: the sound drops out), so save when nothing plays, not on every knob step */
#define SETTINGS_MAGIC 0x59474E44u              /* "DNGY" */
static uint32_t crc32(const uint8_t *p, uint32_t n)
{
    uint32_t c = 0xFFFFFFFFu, k;
    while (n--) {
        c ^= *p++;
        for (k = 0; k < 8u; k++)
            c = c & 1u ? (c >> 1) ^ 0xEDB88320u : c >> 1;
    }
    return ~c;
}
static int sector_load(uint32_t at, void *p, uint32_t n)   /* 0: loaded; else p is untouched */
{
    static uint8_t buf[SETTINGS_MAX];
    uint32_t h[3];
    if (!flash_ok || n > sizeof buf || st_read(at, h, sizeof h) || h[0] != SETTINGS_MAGIC || h[1] != n)
        return -1;
    if (st_read(at + sizeof h, buf, n) || crc32(buf, n) != h[2])
        return -1;
    memcpy(p, buf, n);
    return 0;
}
static int sector_save(uint32_t at, const void *p, uint32_t n)   /* p in RAM, n <= SETTINGS_MAX */
{
    uint32_t h[3] = {SETTINGS_MAGIC, n, 0}, took, chk[3];
    int rc;
    if (!flash_ok || n > SETTINGS_MAX)
        return -1;
    h[2] = crc32(p, n);
    if ((rc = fl_erase4k(at, &took)) != 0)
        return rc;
    if ((rc = fl_write(at + sizeof h, p, n)) != 0)
        return rc;
    if ((rc = fl_write(at, (const uint8_t *)h, sizeof h)) != 0)   /* the header last: a cut save stays invalid */
        return rc;
    /* prove it is really there; an unknown flash part may accept commands and ignore them */
    if (st_read(at, chk, sizeof chk) || memcmp(chk, h, sizeof h))
        return -3;
    return 0;
}
static int settings_load(void *p, uint32_t n)
{
    static uint8_t buf[SETTINGS_MAX];
    uint32_t h[3], m;
    if (!flash_ok || n > sizeof buf || st_read(SETTINGS_AT, h, sizeof h) || h[0] != SETTINGS_MAGIC)
        return -1;
    m = h[1];
    if (m == 0u || m > n)
        return -1;
    if (st_read(SETTINGS_AT + sizeof h, buf, m) || crc32(buf, m) != h[2])
        return -1;
    memset(p, 0, n);
    memcpy(p, buf, m);
    return 0;
}
static int settings_save(const void *p, uint32_t n) { return sector_save(SETTINGS_AT, p, n); }
/* blob i (0..NBLOB-1): one more sector each, the same format (S1Vave: a sequencer pattern) */
static int blob_load(uint32_t i, void *p, uint32_t n) { return i < NBLOB ? sector_load(BLOBS_AT + i * 0x1000u, p, n) : -1; }
static int blob_save(uint32_t i, const void *p, uint32_t n) { return i < NBLOB ? sector_save(BLOBS_AT + i * 0x1000u, p, n) : -1; }
/* program sector i (0..NPSECT-1): the same format (S2Vave: 33 user programs each) */
static int psect_load(uint32_t i, void *p, uint32_t n) { return i < NPSECT ? sector_load(PSECT_AT + i * 0x1000u, p, n) : -1; }
static int psect_save(uint32_t i, const void *p, uint32_t n)
{
    if (i >= NPSECT) return -1;
    fm1_wdt_feed();                             /* (one save may erase several sectors in a row) */
    return sector_save(PSECT_AT + i * 0x1000u, p, n);
}
/* wave sector: custom OSC DRAW tables & OSC CHOP masks for the 99 programs (legacy read-only migration) */
static int wsect_load(void *p, uint32_t n) { return sector_load(WSECT_AT, p, n); }
static int wsect_save(const void *p, uint32_t n)
{
    fm1_wdt_feed();
    return sector_save(WSECT_AT, p, n);
}
/* unified bank sector i (0..NBANK-1): 16 (patch + draw/chop) presets per 4 KiB sector */
static int bsect_load(uint32_t i, void *p, uint32_t n) { return i < NBANK ? sector_load(BSECT_AT + i * 0x1000u, p, n) : -1; }
static int bsect_save(uint32_t i, const void *p, uint32_t n)
{
    if (i >= NBANK) return -1;
    fm1_wdt_feed();
    return sector_save(BSECT_AT + i * 0x1000u, p, n);
}
#if BOARD_SMK37
/* the store's owner (the kit's convention, smk_store.h): our tag, load as ever; anything else (the stock settings,
 * another port's data) is cleared once and the tag written, before the audio starts */
static uint8_t smk_store_cleared, smk_trim_ok;   /* (the panel check shows them) */
static uint32_t smk_jedec;
static void smk_owner_check(void)
{
    uint8_t tag[16], want[16];
    uint32_t i, ours = 1, took;
    if (!flash_ok)
        return;
    smk_owner_tag(want);
    if (st_read(OWNER_AT, tag, 16))
        return;
    for (i = 0; i < 16u; i++)
        ours &= tag[i] == want[i];
    if (ours)
        return;
    fl_erase4k(SETTINGS_AT, &took);
    for (i = 0; i < NBLOB; i++) {
        fm1_wdt_feed();                         /* (~50 ms an erase) */
        fl_erase4k(BLOBS_AT + i * 0x1000u, &took);
    }
    for (i = 0; i < NPSECT; i++) {
        fm1_wdt_feed();
        fl_erase4k(PSECT_AT + i * 0x1000u, &took);
    }
    fm1_wdt_feed();
    fl_erase4k(WSECT_AT, &took);
    for (i = 0; i < NBANK; i++) {
        fm1_wdt_feed();
        fl_erase4k(BSECT_AT + i * 0x1000u, &took);
    }
    fl_erase4k(OWNER_AT, &took);
    fl_write(OWNER_AT, want, 16);
    smk_store_cleared = 1;
}
/* the factory key / pad velocity curves (USRTRIM 0xC1000, read only; smk_input.h checks them, else its defaults) */
static void smk_trim_read(void)
{
    static uint8_t rec[0x22Cu];
    if (flash_ok && !st_read(SMK_TRIM_FLASH, rec, sizeof rec))
        smk_trim_ok = (uint8_t)smk_trim_load(rec);
}
#endif

/* ---- MIDI over USB: 4-byte USB-MIDI packets, cable 0 */
static int midi_get(uint8_t *st, uint8_t *d1, uint8_t *d2)   /* 1 (USB) or 3 (BT): a message (status, data 1, data 2) */
{
    uint32_t pk;
    if (mi_r == mi_w) {
#if FK_BLE
        if (fk_ble_get(&pk)) {
            *st = (uint8_t)(pk >> 8);
            *d1 = (uint8_t)(pk >> 16);
            *d2 = (uint8_t)(pk >> 24);
            return 3;
        }
#endif
        return 0;
    }
    pk = midi_in_q[mi_r % MQ];
    mi_r++;
    *st = (uint8_t)(pk >> 8);
    *d1 = (uint8_t)(pk >> 16);
    *d2 = (uint8_t)(pk >> 24);
    return 1;
}
static void midi_send(uint32_t st, uint32_t d1, uint32_t d2)   /* from the main loop only */
{
    const uint32_t pk = (st >> 4) | st << 8 | (d1 & 0x7Fu) << 16 | (d2 & 0x7Fu) << 24;
    midi_out_event(pk);
#if FK_BLE
    (void)fk_ble_send(pk);
#endif
}

/* ---- the timer: 10 kHz key scan, milliseconds, USB at 2 kHz. It outranks the audio ISR; nested in a
 * render it only scans, counts and feeds the USB audio stream (as sloopDX main.c) */
static volatile uint8_t in_audio;
void fm1_timer5_irq(void)
{
    static uint32_t sub, owed, last, acc;
    uint32_t t0 = fm1_ticks(), usb_due = sub % 5u == 0u;
    fm1_timer5_ack();
    fm1_input_tick();
    acc += t0 - last;
    last = t0;
    while (acc >= 1000u * FM1_TICKS_PER_US) {
        acc -= 1000u * FM1_TICKS_PER_US;
        fm1_ms++;
    }
    if (usb_due)
        owed |= 1u;
#if FELUCCA_UART
    if (sub % 5u == 2u)
        owed |= 2u;                             /* 2 kHz: <= ~7 bytes per call at 31250 baud */
#endif
    if (++sub == 10u)
        sub = 0;
#if !FELUCCA_UAC                                /* MIDI only: the USB poll keeps its 2 kHz, nested in a render too (as zp12,
                                                   whose MIDI out works on the device; S1Vave's babbled with the poll put off) */
    if (usb_due)
        usb_poll();
#if FELUCCA_UART
    if (owed & 2u)
        uart_midi_poll();
#endif
    owed = 0;
    return;
#endif
    if (in_audio) {
        if (usb_due)
            UAC_ONLY(uac_service());
        return;
    }
    if (owed & 1u)
        usb_poll();
#if FELUCCA_UART
    if (owed & 2u)
        uart_midi_poll();
#endif
    owed = 0;
}
extern void isr_timer5(void);

/* ---- the sound: ALNK0 I2S, two halves; the app renders, the MASTER knob scales, Q15 -> 24 bit (-6 dBFS ceiling) */
static int32_t abuf[2u * HALF_WORDS] __attribute__((aligned(4)));
static volatile int32_t master_q12 = 2048;
static void app_audio(int32_t *out, uint32_t n);
extern volatile uint32_t engine_ready;
static void app_main(void);

void fm1_alnk0_irq(void)                       /* via isr_alnk0 (hal/fm1_isr.S) */
{
    uint8_t p;
    in_audio = 1;
    p = fm1_audio_pending();
    fm1_audio_ack_aux(p);
    if (p & FM1_AUDIO_HALF) {
        int32_t *o = &abuf[fm1_audio_free_half() * HALF_WORDS];
        uint32_t i, b;
        for (i = 0; i < HALF_WORDS; i++)
            o[i] = 0;
        if (engine_ready && !FK_BLE_QUIET()) {
        UAC_ONLY(uac_render_start());
        app_audio(o, HALF_FRAMES);
        for (i = 0; i < HALF_WORDS; i++) {
            int32_t v = (o[i] * master_q12) >> 12;
            o[i] = v > 32767 ? 32767 : v < -32767 ? -32767 : v;
        }
        for (b = 0; b < HALF_FRAMES; b += 32u)
            UAC_ONLY(uac_tap(o + 2u * b, 32u));   /* the computer records what the speaker plays */
        for (i = 0; i < HALF_WORDS; i++)
            o[i] <<= 7;
        UAC_OUT_ONLY(uac_play(o, HALF_FRAMES));
        }
        fm1_audio_ack_half();
    }
    in_audio = 0;
}
extern void isr_alnk0(void);

/* ---- the main loop's duties: watchdog, USB, the installer's update request, the MASTER knob */
static int32_t knob_avg = 512 * 16;
static int32_t batt_raw;
static uint32_t batt_poll_t;
static int32_t batt_bars_last = 4;

static inline int platform_usb_active(void)
{
    return usb.config && !usb.suspended;
}

static inline int32_t platform_battery_raw(void)
{
    return batt_raw / 16;
}

static void batt_boot(void)
{
    uint32_t i;
    (void)fm1_adc_read(FM1_ADC_BATT);
    int32_t sum = 0, count = 0;
    for (i = 0; i < 4u; i++) {
        int32_t b = fm1_adc_read(FM1_ADC_BATT);
        if (b > 0) { sum += b; count++; }
    }
    if (count > 0) {
        int32_t val = sum / count;
        batt_raw = val * 16;
        batt_bars_last = val >= 618 ? 4 : val >= 590 ? 3 : val >= 561 ? 2 : val >= 530 ? 1 : 0;
    }
}

static inline void batt_poll(void)
{
    if (fm1_ms - batt_poll_t >= 500u) {
        batt_poll_t = fm1_ms;
        (void)fm1_adc_read(FM1_ADC_BATT);
        int32_t b = fm1_adc_read(FM1_ADC_BATT);
        if (b > 0) {
            if (!batt_raw) batt_raw = b * 16;
            else batt_raw += (b * 16 - batt_raw) / 16;
        }
    }
}

static inline int32_t platform_battery_bars(void)
{
    if (platform_usb_active()) return 4;
    int32_t val = batt_raw / 16;
    if (val == 0) return 4;

    /* Calibrated FM-1 SARADC PB1 Li-Po thresholds (~155.15 counts/V, 1:2 divider, 3.3V ref) with hysteresis:
     * 4 bars (~>= 3.98V): enter >= 618, drop < 612
     * 3 bars (~>= 3.80V): enter >= 590, drop < 584
     * 2 bars (~>= 3.62V): enter >= 561, drop < 557 (matches fm1/felucca-bsp low-battery boundary)
     * 1 bar  (~>= 3.42V): enter >= 530, drop < 524
     * 0 bars (<  ~3.42V): blinking red
     */
    int32_t b = batt_bars_last;
    if (b >= 4) {
        if (val < 612) b = 3;
    } else if (b == 3) {
        if (val >= 618) b = 4;
        else if (val < 584) b = 2;
    } else if (b == 2) {
        if (val >= 590) b = 3;
        else if (val < 557) b = 1;
    } else if (b == 1) {
        if (val >= 561) b = 2;
        else if (val < 524) b = 0;
    } else {
        if (val >= 530) b = 1;
    }
    batt_bars_last = b;
    return b;
}

static void master_boot(void)
{
    uint32_t i;
    (void)fm1_adc_read(FM1_ADC_MASTER);
    for (i = 0; i < 3u; i++) {
        int32_t a = fm1_adc_read(FM1_ADC_MASTER);
        if (a >= 0) {
            knob_avg = a * 16;
            uint32_t k10 = (uint32_t)a;
            master_q12 = (int32_t)((k10 * k10) >> 8);
            return;
        }
    }
}

#if FM1_BIG_SCREEN
#include "fm1bs_mirror.c"           /* FM-1 Big Screen (MIT) */
#endif
static void platform_poll(void)
{
    int32_t a;
    fm1_wdt_feed();
    usb_retry(fm1_ms);
#if FK_BLE
    fk_ble_poll();
#endif
    ota_service();
#if FM1_BIG_SCREEN
    fm1bs_service();                        /* FM-1 Big Screen (fm1bs_mirror.c) */
#endif
    if (usb.ota_req) {
        usb.ota_req = 0;
        if (flash_ok)
            ota_session();                      /* returns only if nothing was committed */
    }
    if (usb.uboot_req) {
        fm1_audio_stop();
        lcd_fill(0, 0, 240, 240, C_BLACK);
        draw_text_box(0, 110, 240, &FONT_S, "UBOOT (USB)", C_WHITE, 1);
        usb_detach();
        fm1_delay_ms(30);
        bootguard.pending = 0;
        fm1_enter_uboot();
    }
    if (fm1_ms >= 30000u && bootguard.pending)
        bootguard_clear(&bootguard);            /* 30 s up: this firmware boots */
    batt_poll();
    if ((a = fm1_adc_read(FM1_ADC_MASTER)) >= 0) {
        uint32_t k10;
        knob_avg += (a * 16 - knob_avg) / 8;
        k10 = (uint32_t)(knob_avg / 16);
        master_q12 = (int32_t)((k10 * k10) >> 8);
    }
}

static void fm1_fault(const fm1_crash_t *c)
{
    char b[12];
    uint32_t i, t0, v[3] = {c->vec, c->pc, c->rets};
    fm1_audio_stop();
    lcd_fill(0, 0, 240, 240, RGB(160, 0, 0));
    draw_text_box(0, 20, 240, &FONT_S, APP_NAME " CRASH", C_WHITE, 1);
    for (i = 0; i < 3u; i++) {
        uint32_t k;
        for (k = 0; k < 8u; k++) b[k] = "0123456789ABCDEF"[(v[i] >> (28u - 4u * k)) & 15u];
        b[8] = 0;
        draw_text_box(10, 60 + i * 20, 220, &FONT_S, b, C_WHITE, 0);
    }
    t0 = fm1_ticks();
    while ((uint32_t)(fm1_ticks() - t0) < 8000u * 1000u * FM1_TICKS_PER_US)
        fm1_wdt_feed();
    fm1_reboot();
}

void fm1_cstart(void)
{
    extern uint32_t _data_start[], _data_end[], _data_load[], _bss_start[], _bss_end[];
    extern uint32_t _pool_start[], _pool_end[], _rt_start[], _rt_end[], _rt_load[];
    extern uint32_t _dsp_start[], _dsp_end[], _dsp_load[];
    extern uint32_t _dspt_start[], _dspt_end[], _dspt_load[];
    uint32_t power_ok, early;
    uint32_t *s, *d, p3, boot_mode;
    fm1_time_init();
    fm1_reset_reason();
    p3 = fm1_boot.p3_rst;
    fm1_wdt_arm(0x0D);
    if ((p3 & 1u) && !(p3 & (4u | 0x40u)))
        bootguard_clear(&bootguard);
    boot_mode = bootguard_begin(&bootguard);
    if (boot_mode == BOOT_ROM)
        fm1_enter_uboot();
    fm1_irq_init();
    for (d = _bss_start; d < _bss_end; d++) *d = 0;
    for (d = _pool_start; d < _pool_end; d++) *d = 0;
    for (s = _data_load, d = _data_start; d < _data_end; s++, d++) *d = *s;
    for (s = _rt_load, d = _rt_start; d < _rt_end; s++, d++) *d = *s;
    for (s = _dsp_load, d = _dsp_start; d < _dsp_end; s++, d++) *d = *s;
    for (s = _dspt_load, d = _dspt_start; d < _dspt_end; s++, d++) *d = *s;
    fm1_code_sync();
    fm1_mailbox_clear();
    power_ok = (uint32_t)fm1_power_init();
    early = fm1_crash.magic == FM1_CRASH_MAGIC && fm1_crash.early;
    fm1_guard_enable(FM1_GUARD_STACK | FM1_GUARD_WRITE | FM1_GUARD_BUS);
    fm1_boot.p3_rst = (uint8_t)p3;
    if (boot_mode == BOOT_RECOVERY || recovery_key())
        recovery_main();                        /* OCT- at power-on: the USB rescue */
#if BOARD_SMK37
    smk_jedec = FL_FAR(fl_jedec_ram)();         /* (the panel check shows it: units may carry another part) */
    flash_id = smk_jedec;
    flash_known = (uint8_t)FL_JEDEC_OK(smk_jedec);
    flash_ok = flash_known || (flash_id != 0u && flash_id != 0xFFFFFFu);
#else
    flash_id = FL_FAR(fl_jedec_ram)();
    flash_known = (uint8_t)FL_JEDEC_OK(flash_id);
    /* an unlisted part is allowed: the save verifies itself by reading back */
    flash_ok = flash_known || (flash_id != 0u && flash_id != 0xFFFFFFu);
#endif
#if FK_BLE
    {
        static uint8_t uid[16];
        fk_ble_attach(flash_ok && FL_FAR(fk_ble_uid_ram)(uid) == 0 ? uid : 0);
    }
#endif
    ota_boot_cleanup();
    lcd_init();
    lcd_fill(0, 0, 240, 240, C_BLACK);
    fm1_input_init();
    fm1_adc_init();
    master_boot();
    batt_boot();
#if BOARD_SMK37
    smk_trim_read();                            /* (after fm1_input_init: it sets the defaults first) */
    smk_owner_check();
#endif
#if MELODEE_DUAL_CORE
    s2_core1_start(power_ok, early);
#else
    (void)power_ok; (void)early;
#endif
    fm1_guard_enable(FM1_GUARD_PC);
    fm1_audio_init(abuf, HALF_WORDS, isr_alnk0, 3);   /* (abuf is zero: .bss) */
    usb_start();
#if FELUCCA_UART
    uart_midi_init();                           /* before TIMER5: PORTH read-modify-write */
#endif
    fm1_timer5_start(isr_timer5, 4);
    fm1_guard_lock_top();
    fm1_irq_enable_all();
    app_main();
    for (;;)
        platform_poll();
}
#endif
#if FM1_BIG_SCREEN
static volatile uint32_t fm1bs_full_pending;   /* FM-1 Big Screen: a new viewer: s1vave.c's main loop redraws it all */
static void fm1bs_redraw(void) { fm1bs_full_pending = 1; }
#endif
