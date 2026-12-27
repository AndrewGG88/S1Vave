/* SPDX-License-Identifier: GPL-3.0-only */
#include "PluginEditor.h"

void S2VaveAudioProcessorEditor::RackContent::paint(juce::Graphics& g)
{
    g.fillAll(S2Col::bg);
    for (const auto& p : panels)
    {
        auto rf = p.r.toFloat();
        g.setColour(S2Col::panelBg);
        g.fillRoundedRectangle(rf, 6.0f);
        g.setColour(S2Col::panelBorder);
        g.drawRoundedRectangle(rf, 6.0f, 1.0f);
        g.setColour(p.col);
        g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
        g.drawText(p.title, p.r.getX() + 10, p.r.getY() + 6, p.r.getWidth() - 20, 18, juce::Justification::centredLeft);
    }
}

S2VaveAudioProcessorEditor::KnobItem& S2VaveAudioProcessorEditor::addKnob(const char* paramId, const char* title, juce::Colour accent)
{
    auto item = std::make_unique<KnobItem>();
    item->slider = std::make_unique<juce::Slider>();
    item->slider->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    item->slider->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 58, 14);
    item->slider->setColour(juce::Slider::rotarySliderFillColourId, accent);
    item->slider->setMouseDragSensitivity(140);
    item->label = std::make_unique<juce::Label>("", title);
    item->label->setFont(juce::FontOptions(9.5f, juce::Font::bold));
    item->label->setColour(juce::Label::textColourId, S2Col::textDim);
    item->label->setJustificationType(juce::Justification::centred);
    rack.addAndMakeVisible(*item->slider);
    rack.addAndMakeVisible(*item->label);
    if (proc.apvts.getParameter(paramId))
        item->att = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(proc.apvts, paramId, *item->slider);
    auto& ref = *item;
    knobs.push_back(std::move(item));
    return ref;
}

S2VaveAudioProcessorEditor::ChoiceItem& S2VaveAudioProcessorEditor::addChoice(const char* paramId, const char* title)
{
    auto item = std::make_unique<ChoiceItem>();
    item->box = std::make_unique<juce::ComboBox>();
    int idx = s2_param_by_id(paramId);
    s2_param_info_t meta{};
    if (idx >= 0 && s2_param_meta(idx, &meta) && meta.choices)
        for (int k = 0; k < meta.n_choices; ++k)
            item->box->addItem(meta.choices[k], k + 1);
    rack.addAndMakeVisible(*item->box);
    if (title)
    {
        item->label = std::make_unique<juce::Label>("", title);
        item->label->setFont(juce::FontOptions(9.0f, juce::Font::bold));
        item->label->setColour(juce::Label::textColourId, S2Col::textDim);
        item->label->setJustificationType(juce::Justification::centred);
        rack.addAndMakeVisible(*item->label);
    }
    if (proc.apvts.getParameter(paramId))
        item->att = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(proc.apvts, paramId, *item->box);
    auto& ref = *item;
    choices.push_back(std::move(item));
    return ref;
}

S2VaveAudioProcessorEditor::ToggleItem& S2VaveAudioProcessorEditor::addToggle(const char* paramId, const char* title)
{
    auto item = std::make_unique<ToggleItem>();
    item->btn = std::make_unique<juce::TextButton>(title);
    item->btn->setClickingTogglesState(true);
    rack.addAndMakeVisible(*item->btn);
    if (proc.apvts.getParameter(paramId))
        item->att = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.apvts, paramId, *item->btn);
    auto& ref = *item;
    toggles.push_back(std::move(item));
    return ref;
}

/* Official S1VAVE vector logo (s1vave-main/assets/logo.svg) */
static const char* const kS1VaveLogoSvg = R"svg(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1000 190" width="1000" height="190">
  <defs><style>.primary-text{fill:#F2F6FA;}.accent-green{fill:#00C885;}</style></defs>
  <g>
    <path class="primary-text" d="M 191 16 Q 199 16 199 24 L 199 40 Q 199 48 191 48 L 76 48 A 16 16 0 0 0 60 64 A 16 16 0 0 0 76 80 L 154 80 A 45 45 0 0 1 199 125 L 199 129 A 45 45 0 0 1 154 174 L 33 174 Q 25 174 25 166 L 25 150 Q 25 142 33 142 L 148 142 A 16 16 0 0 0 164 126 A 16 16 0 0 0 148 110 L 70 110 A 45 45 0 0 1 25 65 L 25 61 A 45 45 0 0 1 70 16 Z" />
    <path class="primary-text" d="M 263 16 L 289 16 Q 297 16 297 24 L 297 166 Q 297 174 289 174 L 266 174 Q 258 174 258 166 L 258 56 L 234 63 Q 226 65 226 57 L 226 42 Q 226 35 232 32 L 256 18 Q 260 16 263 16 Z" />
    <path class="accent-green" d="M 326 16 L 348 16 Q 356 16 359 23 L 407 119 A 7 7 0 0 0 419 119 L 467 23 Q 470 16 478 16 L 500 16 Q 508 16 504 24 L 440 152 A 30 30 0 0 1 386 152 L 322 24 Q 318 16 326 16 Z" />
    <path class="primary-text" d="M 535 38 A 30 30 0 0 1 589 38 L 653 166 Q 657 174 649 174 L 627 174 Q 619 174 616 167 L 568 71 A 7 7 0 0 0 556 71 L 508 167 Q 505 174 497 174 L 475 174 Q 467 174 471 166 Z" />
    <rect class="accent-green" x="546" y="114" width="32" height="60" rx="8" />
    <path class="primary-text" d="M 624 16 L 646 16 Q 654 16 657 23 L 705 119 A 7 7 0 0 0 717 119 L 765 23 Q 768 16 776 16 L 798 16 Q 806 16 802 24 L 738 152 A 30 30 0 0 1 684 152 L 620 24 Q 616 16 624 16 Z" />
    <path class="primary-text" d="M 850 16 L 966 16 Q 974 16 974 24 L 974 40 Q 974 48 966 48 L 863 48 A 8 8 0 0 0 855 56 L 855 72 A 8 8 0 0 0 863 80 L 956 80 Q 964 80 964 88 L 964 102 Q 964 110 956 110 L 863 110 A 8 8 0 0 0 855 118 L 855 134 A 8 8 0 0 0 863 142 L 966 142 Q 974 142 974 150 L 974 166 Q 974 174 966 174 L 850 174 A 34 34 0 0 1 816 140 L 816 50 A 34 34 0 0 1 850 16 Z" />
  </g>
</svg>)svg";

S2VaveAudioProcessorEditor::S2VaveAudioProcessorEditor(S2VaveAudioProcessor& p)
    : AudioProcessorEditor(&p),
      proc(p),
      fltCurve(p, CurveDisplayComponent::Kind::Filter, S2Col::orange),
      envCurve(p, CurveDisplayComponent::Kind::Env, S2Col::teal),
      lfoCurve(p, CurveDisplayComponent::Kind::Lfo, S2Col::blue),
      drawComp(p),
      chopComp(p),
      seqPanel(p),
      keyboardBar(p)
{
    setLookAndFeel(&lnf);

    /* Header */
    if (auto xml = juce::XmlDocument::parse(kS1VaveLogoSvg))
        logoDrawable = juce::Drawable::createFromSVG(*xml);

    brandLbl.setText("S1VAVE", juce::dontSendNotification);
    brandLbl.setFont(juce::FontOptions(20.0f, juce::Font::bold));
    brandLbl.setColour(juce::Label::textColourId, juce::Colours::white);
    if (!logoDrawable)
        addAndMakeVisible(brandLbl);

    badgeLbl.setText("V3.0", juce::dontSendNotification);
    badgeLbl.setFont(juce::FontOptions(9.5f, juce::Font::bold));
    badgeLbl.setColour(juce::Label::backgroundColourId, S2Col::teal);
    badgeLbl.setColour(juce::Label::textColourId, juce::Colours::black);
    badgeLbl.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(badgeLbl);

    segDisplay.setFont(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(), 16.0f, juce::Font::bold));
    segDisplay.setColour(juce::Label::backgroundColourId, S2Col::segBg);
    segDisplay.setColour(juce::Label::textColourId, S2Col::segRed);
    segDisplay.setColour(juce::Label::outlineColourId, S2Col::panelBorder);
    segDisplay.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(segDisplay);

    for (int i = 0; i < S2_NPROG; ++i)
        presetBox.addItem(proc.getProgramName(i), i + 1);
    presetBox.onChange = [this] { proc.loadProgram(presetBox.getSelectedId() - 1); refreshHeader(); };
    addAndMakeVisible(presetBox);

    prevBtn.onClick = [this] { proc.loadProgram((proc.getCurrentProgram() + S2_NPROG - 1) % S2_NPROG); refreshHeader(); };
    nextBtn.onClick = [this] { proc.loadProgram((proc.getCurrentProgram() + 1) % S2_NPROG); refreshHeader(); };
    initBtn.onClick = [this] { proc.initLivePatch(); refreshHeader(); };
    saveBtn.onClick = [this] { proc.saveProgram(proc.getCurrentProgram()); refreshHeader(); };
    renameBtn.onClick = [this] {
        auto* aw = new juce::AlertWindow("Rename Patch", "Enter patch name (max 9 chars):", juce::MessageBoxIconType::NoIcon);
        aw->addTextEditor("name", proc.getLiveName());
        aw->addButton("OK", 1);
        aw->addButton("Cancel", 0);
        aw->enterModalState(true, juce::ModalCallbackFunction::create([this, aw](int r) {
            if (r == 1) { proc.renameLivePatch(aw->getTextEditorContents("name")); refreshHeader(); }
            delete aw;
        }), true);
    };

    playBtn.setClickingTogglesState(true);
    playBtn.onClick = [this] {
        bool run = playBtn.getToggleState();
        proc.setSeqRunning(run);
        playBtn.setButtonText(run ? "STOP" : "PLAY");
    };

    transpLbl.setFont(juce::FontOptions(11.0f, juce::Font::bold));
    transpLbl.setColour(juce::Label::textColourId, S2Col::teal);
    transpLbl.setJustificationType(juce::Justification::centred);
    transpDn.onClick = [this] {
        if (auto* prm = proc.apvts.getParameter("transpose"))
            prm->setValueNotifyingHost(juce::jlimit(0.0f, 1.0f, prm->getValue() - 1.0f / 124.0f));
    };
    transpUp.onClick = [this] {
        if (auto* prm = proc.apvts.getParameter("transpose"))
            prm->setValueNotifyingHost(juce::jlimit(0.0f, 1.0f, prm->getValue() + 1.0f / 124.0f));
    };

    volLbl.setText("VOL", juce::dontSendNotification);
    volLbl.setFont(juce::FontOptions(9.0f, juce::Font::bold));
    volLbl.setColour(juce::Label::textColourId, S2Col::textDim);
    volLbl.setJustificationType(juce::Justification::centred);
    volSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    volSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    volSlider.setColour(juce::Slider::rotarySliderFillColourId, S2Col::teal);
    if (proc.apvts.getParameter("volume"))
        volAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(proc.apvts, "volume", volSlider);

    /* Unison Multi-Engine Stack Strip (Header Row 1) */
    uniTitleLbl.setText("UNISON", juce::dontSendNotification);
    uniTitleLbl.setFont(juce::FontOptions(9.5f, juce::Font::bold));
    uniTitleLbl.setColour(juce::Label::textColourId, S2Col::teal);
    uniTitleLbl.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(uniTitleLbl);

    uniVoicesBox.addItem("1x", 1);
    uniVoicesBox.addItem("2x", 2);
    uniVoicesBox.addItem("3x", 3);
    uniVoicesBox.addItem("4x", 4);
    addAndMakeVisible(uniVoicesBox);
    if (proc.apvts.getParameter("uni_voices"))
        uniVoicesAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(proc.apvts, "uni_voices", uniVoicesBox);

    uniDetLbl.setText("DET", juce::dontSendNotification);
    uniDetLbl.setFont(juce::FontOptions(9.0f, juce::Font::bold));
    uniDetLbl.setColour(juce::Label::textColourId, S2Col::textDim);
    uniDetLbl.setJustificationType(juce::Justification::centredRight);
    addAndMakeVisible(uniDetLbl);

    uniDetSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    uniDetSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 44, 18);
    uniDetSlider.setColour(juce::Slider::trackColourId, S2Col::blue);
    uniDetSlider.setColour(juce::Slider::thumbColourId, S2Col::teal);
    addAndMakeVisible(uniDetSlider);
    if (proc.apvts.getParameter("uni_detune"))
        uniDetAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(proc.apvts, "uni_detune", uniDetSlider);

    uniSprLbl.setText("SPR", juce::dontSendNotification);
    uniSprLbl.setFont(juce::FontOptions(9.0f, juce::Font::bold));
    uniSprLbl.setColour(juce::Label::textColourId, S2Col::textDim);
    uniSprLbl.setJustificationType(juce::Justification::centredRight);
    addAndMakeVisible(uniSprLbl);

    uniSprSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    uniSprSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 40, 18);
    uniSprSlider.setColour(juce::Slider::trackColourId, S2Col::orange);
    uniSprSlider.setColour(juce::Slider::thumbColourId, S2Col::teal);
    addAndMakeVisible(uniSprSlider);
    if (proc.apvts.getParameter("uni_spread"))
        uniSprAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(proc.apvts, "uni_spread", uniSprSlider);

    uniFreeBtn.setClickingTogglesState(true);
    uniFreeBtn.setColour(juce::TextButton::buttonOnColourId, S2Col::teal);
    uniFreeBtn.setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    addAndMakeVisible(uniFreeBtn);
    if (proc.apvts.getParameter("uni_free"))
        uniFreeAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.apvts, "uni_free", uniFreeBtn);
    uniFreeBtn.onClick = [this] { refreshUnisonControls(); };
    uniVoicesBox.onChange = [this] { refreshUnisonControls(); };

    addAndMakeVisible(prevBtn);
    addAndMakeVisible(nextBtn);
    addAndMakeVisible(initBtn);
    addAndMakeVisible(renameBtn);
    addAndMakeVisible(saveBtn);
    addAndMakeVisible(playBtn);
    addAndMakeVisible(transpDn);
    addAndMakeVisible(transpUp);
    addAndMakeVisible(transpLbl);
    addAndMakeVisible(volLbl);
    addAndMakeVisible(volSlider);

    /* Scrollable Rack */
    viewport.setViewedComponent(&rack, false);
    viewport.setScrollBarsShown(true, false);
    addAndMakeVisible(viewport);

    /* Panel 1: OSC 1 & SUB */
    cRange     = &addChoice("range");
    kSaw       = &addKnob("saw_lvl", "SAW", S2Col::teal);
    kPulse     = &addKnob("pulse_lvl", "PULSE", S2Col::teal);
    kPwm       = &addKnob("pwm_depth", "PWM", S2Col::gold);
    cPwmSrc    = &addChoice("pwm_src", "PWM SRC");
    kSub       = &addKnob("sub_lvl", "SUB", S2Col::teal);
    cSubType   = &addChoice("sub_type", "TYPE");
    kNoise     = &addKnob("noise_lvl", "NOISE", S2Col::teal);
    cNoiseMode = &addChoice("noise_mode", "N-TYPE");
    kFine      = &addKnob("fine_tune", "FINE", S2Col::teal);

    /* Panel 2: OSC 2 & MOD */
    cOsc2Wave  = &addChoice("osc2_wave");
    kOsc2Lvl   = &addKnob("osc2_lvl", "O2 LVL", S2Col::blue);
    kOsc2Shape = &addKnob("osc2_shape", "SHAPE", S2Col::blue);
    kOsc2Semi  = &addKnob("osc2_semi", "SEMI", S2Col::blue);
    kOsc2Det   = &addKnob("osc2_detune", "DETUNE", S2Col::blue);
    tSync      = &addToggle("osc_sync", "SYNC");
    kFm        = &addKnob("osc_fm", "X-FM", S2Col::blue);
    kRing      = &addKnob("ring_lvl", "RING", S2Col::blue);
    kSpread    = &addKnob("spread", "SPREAD", S2Col::blue);
    kDetune    = &addKnob("detune", "U-DET", S2Col::blue);

    /* Panel 3: FILTER */
    cFltColor  = &addChoice("flt_color");
    kCut       = &addKnob("cutoff", "CUTOFF", S2Col::orange);
    kReso      = &addKnob("reso", "RESO", S2Col::orange);
    kFenv      = &addKnob("fenv_amt", "ENV AMT", S2Col::orange);
    kKeyTrk    = &addKnob("key_follow", "KEYTRK", S2Col::orange);
    kFltBend   = &addKnob("filter_bend", "BEND", S2Col::orange);
    rack.addAndMakeVisible(fltCurve);

    /* Panel 4: ENVELOPE */
    cAmpMode   = &addChoice("amp_mode");
    cEnvTrg    = &addChoice("env_trg");
    kAtt       = &addKnob("attack", "ATTACK", S2Col::teal);
    kDec       = &addKnob("decay", "DECAY", S2Col::teal);
    kSus       = &addKnob("sustain", "SUSTAIN", S2Col::teal);
    kRel       = &addKnob("release", "RELEASE", S2Col::teal);
    rack.addAndMakeVisible(envCurve);

    /* Panel 5: LFO 1 & 2 */
    cLfoWave   = &addChoice("lfo_wave");
    kLfoRate   = &addKnob("lfo_rate", "RATE", S2Col::blue);
    kLfoPitch  = &addKnob("lfo_pitch", "PITCH", S2Col::blue);
    kLfoFlt    = &addKnob("flfo_amt", "FILTER", S2Col::blue);
    kLfoMod    = &addKnob("mod_depth", "MOD", S2Col::blue);
    kOscBend   = &addKnob("osc_bend", "BEND", S2Col::blue);
    tLfoSync   = &addToggle("lfo_sync", "SYNC");
    tLfoTrig   = &addToggle("lfo_trig", "TRIG");
    tLfoFast   = &addToggle("lfo_mode", "FAST");
    cMod2Wave  = &addChoice("mod2_wave", "L2 WV");
    kMod2Rate  = &addKnob("mod2_rate", "L2 RT", S2Col::blue);
    cMod2Tgt   = &addChoice("mod2_tgt", "TARGET");
    kMod2Amt   = &addKnob("mod2_amt", "L2 AMT", S2Col::blue);
    cMod2Pol   = &addChoice("mod2_pol", "POL");
    rack.addAndMakeVisible(lfoCurve);

    /* Panel 6: EFFECTS & PHASER */
    cChoMode   = &addChoice("cho_mode");
    ecoBtn.setClickingTogglesState(true);
    ecoBtn.onClick = [this] {
        bool eco = ecoBtn.getToggleState();
        proc.setEcoMode(eco);
        ecoBtn.setButtonText(eco ? "ECO MODE" : "HQ MODE");
    };
    rack.addAndMakeVisible(ecoBtn);
    kDlyTime   = &addKnob("dly_time", "DLY TM", S2Col::orange);
    kDlyLvl    = &addKnob("dly_lvl", "DLY LVL", S2Col::orange);
    kDlyFb     = &addKnob("dly_fb", "DLY FB", S2Col::orange);
    cDlySync   = &addChoice("dly_sync", "MODE");
    kRevTime   = &addKnob("rev_time", "REV TM", S2Col::orange);
    kRevLvl    = &addKnob("rev_lvl", "REV LVL", S2Col::orange);
    kRevPre    = &addKnob("rev_pre", "PRE", S2Col::orange);
    cRevType   = &addChoice("rev_type", "REV TP");
    cPhrType   = &addChoice("phaser_type", "PHASER");
    cPhrStage  = &addChoice("phaser_stage", "STG");
    kPhrMix    = &addKnob("phaser_mix", "PHR MX", S2Col::blue);
    kPhrRate   = &addKnob("phaser_rate", "PHR SPD", S2Col::blue);
    kPhrMod    = &addKnob("phaser_mod", "PHR MOD", S2Col::blue);
    kPhrFb     = &addKnob("phaser_fb", "PHR FB", S2Col::blue);
    kPhrFreq   = &addKnob("phaser_freq", "PHR FRQ", S2Col::blue);
    kPhrSpread = &addKnob("phaser_spread", "PHR SPRD", S2Col::blue);
    cFxMode    = &addChoice("fx_mode", "ADV FX");
    kFxAmt     = &addKnob("fx_amt", "FX AMT", S2Col::blue);
    kFxMix     = &addKnob("fx_mix", "FX MIX", S2Col::blue);

    /* Panel 7: OSC DRAW & OSC CHOP */
    cDrawSw    = &addChoice("draw_sw");
    kDrawMult  = &addKnob("draw_mult", "MULT", S2Col::teal);
    rack.addAndMakeVisible(drawComp);
    auto wireDraw = [this](juce::TextButton& b, int m) { b.onClick = [this, m] { drawComp.applyPreset(m); }; rack.addAndMakeVisible(b); };
    wireDraw(drawSaw, 0); wireDraw(drawSqr, 1); wireDraw(drawTri, 2); wireDraw(drawRnd, 3); wireDraw(drawClr, 4);

    kChopOvtn  = &addKnob("chop_ovtn", "OVTN", S2Col::orange);
    kChopComb  = &addKnob("chop_comb", "COMB", S2Col::orange);
    chopTgtBox.addItem("SQR", 1); chopTgtBox.addItem("SAW", 2); chopTgtBox.addItem("SUB", 3); chopTgtBox.addItem("NOISE", 4);
    chopTgtBox.setSelectedId(1, juce::dontSendNotification);
    chopTgtBox.onChange = [this] { chopComp.setTarget(chopTgtBox.getSelectedId() - 1); };
    rack.addAndMakeVisible(chopTgtBox);
    rack.addAndMakeVisible(chopComp);
    auto wireChop = [this](juce::TextButton& b, uint16_t m) { b.onClick = [this, m] { chopComp.applyPreset(m); }; rack.addAndMakeVisible(b); };
    wireChop(chopAll, 0xFFFF); wireChop(chopAlt, 0x5555); wireChop(chopOdd, 0xAAAA); wireChop(chopQtr, 0x1111); wireChop(chopClr, 0x0000);

    /* Panel 8: SEQUENCER */
    rack.addAndMakeVisible(seqPanel);

    /* Panel 9: IO & FM-1 SYNC */
    auto addIo = [this](juce::TextButton& b, juce::Colour col, std::function<void()> fn) {
        b.setColour(juce::TextButton::buttonColourId, col.darker(0.45f));
        b.onClick = std::move(fn);
        rack.addAndMakeVisible(b);
    };
    addIo(fxpSaveBtn, S2Col::teal, [this] {
        chooseSaveFile("Save S1Vave Patch", "s1vave_patch.fxp", "*.fxp", [this](const juce::File& f) {
            proc.setStatusText(proc.saveFxpToFile(f) ? "SAVED " + f.getFileName() : "FXP SAVE FAILED");
        });
    });
    addIo(fxbSaveBtn, S2Col::teal, [this] {
        chooseSaveFile("Save S1Vave Bank (128)", "s1vave_bank.fxb", "*.fxb", [this](const juce::File& f) {
            proc.setStatusText(proc.saveFxbToFile(f) ? "SAVED " + f.getFileName() : "FXB SAVE FAILED");
        });
    });
    addIo(fxLoadBtn, juce::Colour(0xff3a3f46), [this] {
        chooseOpenFile("Load .fxp / .fxb / .s1seq", "*.fxp;*.fxb;*.s1seq", [this](const juce::File& f) {
            proc.setStatusText(proc.loadFxpOrFxbFile(f));
            refreshHeader();
            seqPanel.refreshFromEngine();
        });
    });
    addIo(fm1GrabBtn, S2Col::orange, [this] { proc.fm1.startJob(Fm1SysEx::Job::GrabLive); });
    addIo(fm1SendBtn, S2Col::orange, [this] { proc.fm1.startJob(Fm1SysEx::Job::SendLive); });
    addIo(fm1GrabAllBtn, S2Col::orange, [this] { proc.fm1.startJob(Fm1SysEx::Job::GrabAll); });
    addIo(fm1SendAllBtn, S2Col::orange, [this] {
        juce::Component::SafePointer<S2VaveAudioProcessorEditor> safeThis(this);
        juce::AlertWindow::showOkCancelBox(
            juce::MessageBoxIconType::WarningIcon,
            "Overwrite All FM-1 Patches?",
            "Sending the full 128-patch bank to your FM-1 will OVERWRITE all patches currently stored on the hardware.\n\n"
            "Consider backing up your FM-1 first with GRAB 128 + SAVE FXB.\n\n"
            "Continue sending all 128 patches to FM-1?",
            "Overwrite FM-1",
            "Cancel",
            this,
            juce::ModalCallbackFunction::create([safeThis](int result) {
                if (safeThis == nullptr) return;
                if (result != 0)
                    safeThis->proc.fm1.startJob(Fm1SysEx::Job::SendAll);
                else
                    safeThis->proc.setStatusText("SEND 128 CANCELLED");
            }));
    });
    addIo(seqGrabBtn, S2Col::blue, [this] { proc.fm1.startJob(Fm1SysEx::Job::GrabSeq); });
    addIo(seqSendBtn, S2Col::blue, [this] { proc.fm1.startJob(Fm1SysEx::Job::SendSeq); });
    addIo(seqSaveBtn, juce::Colour(0xff3a3f46), [this] {
        chooseSaveFile("Save Sequence", "s1vave_ptn.s1seq", "*.s1seq", [this](const juce::File& f) {
            proc.setStatusText(proc.saveSeqToFile(f) ? "SAVED " + f.getFileName() : "SEQ SAVE FAILED");
        });
    });
    addIo(seqLoadBtn, juce::Colour(0xff3a3f46), [this] {
        chooseOpenFile("Load Sequence", "*.s1seq", [this](const juce::File& f) {
            proc.setStatusText(proc.loadSeqFromFile(f) ? "LOADED SEQ" : "BAD SEQ FILE");
            seqPanel.refreshFromEngine();
        });
    });
    addIo(midExpBtn, S2Col::teal, [this] {
        chooseSaveFile("Export MIDI", "s1vave_ptn.mid", "*.mid", [this](const juce::File& f) {
            proc.setStatusText(proc.exportMidiToFile(f) ? "EXPORTED " + f.getFileName() : "MIDI EXPORT FAILED");
        });
    });

    ioStatusLbl.setFont(juce::FontOptions(11.0f, juce::Font::bold));
    ioStatusLbl.setColour(juce::Label::textColourId, S2Col::tealBright);
    ioStatusLbl.setJustificationType(juce::Justification::centredRight);
    rack.addAndMakeVisible(ioStatusLbl);

    addAndMakeVisible(keyboardBar);

    setResizable(true, true);
    setResizeLimits(880, 580, 1600, 1080);
    setSize(1160, 780);

    refreshHeader();
    startTimerHz(30);
}

S2VaveAudioProcessorEditor::~S2VaveAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel(nullptr);
}

void S2VaveAudioProcessorEditor::chooseSaveFile(const juce::String& title, const juce::String& defaultName,
                                                const juce::String& pattern, std::function<void(const juce::File&)> fn)
{
    auto startDir = juce::File::getSpecialLocation(juce::File::userMusicDirectory).getChildFile("VIBE FM").getChildFile("s1vave");
    startDir.createDirectory();
    fileChooser = std::make_unique<juce::FileChooser>(title, startDir.getChildFile(defaultName), pattern);
    fileChooser->launchAsync(juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles | juce::FileBrowserComponent::warnAboutOverwriting,
        [fn = std::move(fn)](const juce::FileChooser& fc) {
            auto f = fc.getResult();
            if (f != juce::File{}) fn(f);
        });
}

void S2VaveAudioProcessorEditor::chooseOpenFile(const juce::String& title, const juce::String& pattern,
                                                std::function<void(const juce::File&)> fn)
{
    auto vibeDir = juce::File::getSpecialLocation(juce::File::userMusicDirectory).getChildFile("VIBE FM");
    auto startDir = vibeDir.getChildFile("s1vave");
    if (!startDir.exists()) startDir = vibeDir.getChildFile("s2vave");
    fileChooser = std::make_unique<juce::FileChooser>(title, startDir.exists() ? startDir : juce::File::getSpecialLocation(juce::File::userMusicDirectory), pattern);
    fileChooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
        [fn = std::move(fn)](const juce::FileChooser& fc) {
            auto f = fc.getResult();
            if (f.existsAsFile()) fn(f);
        });
}

void S2VaveAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(S2Col::bg);
    g.setColour(S2Col::headerBg);
    g.fillRect(0, 0, getWidth(), 68);
    g.setColour(S2Col::panelBorder);
    g.drawHorizontalLine(68, 0.0f, static_cast<float>(getWidth()));

    /* Unison pill backdrop in Header Row 1 */
    g.setColour(S2Col::panelBg);
    g.fillRoundedRectangle(210.0f, 4.0f, 484.0f, 27.0f, 5.0f);
    g.setColour(S2Col::panelBorder);
    g.drawRoundedRectangle(210.0f, 4.0f, 484.0f, 27.0f, 5.0f, 1.0f);

    if (logoDrawable)
        logoDrawable->drawWithin(g, juce::Rectangle<float>(12.0f, 5.0f, 122.0f, 24.0f),
                                 juce::RectanglePlacement::xLeft | juce::RectanglePlacement::yMid, 1.0f);
}

void S2VaveAudioProcessorEditor::resized()
{
    int w = getWidth();
    int h = getHeight();

    /* Header row 1 */
    brandLbl.setBounds(12, 4, 122, 28);
    badgeLbl.setBounds(142, 8, 56, 18);

    uniTitleLbl.setBounds(216, 7, 52, 22);
    uniVoicesBox.setBounds(270, 7, 52, 22);
    uniDetLbl.setBounds(328, 7, 26, 22);
    uniDetSlider.setBounds(354, 7, 122, 22);
    uniSprLbl.setBounds(482, 7, 26, 22);
    uniSprSlider.setBounds(508, 7, 116, 22);
    uniFreeBtn.setBounds(630, 7, 56, 22);

    transpDn.setBounds(w - 236, 7, 24, 22);
    transpLbl.setBounds(w - 210, 7, 46, 22);
    transpUp.setBounds(w - 162, 7, 24, 22);
    playBtn.setBounds(w - 126, 7, 60, 22);
    volLbl.setBounds(w - 58, 2, 46, 12);
    volSlider.setBounds(w - 50, 12, 32, 22);

    /* Header row 2 */
    segDisplay.setBounds(12, 36, 220, 24);
    prevBtn.setBounds(244, 36, 26, 24);
    presetBox.setBounds(274, 36, 200, 24);
    nextBtn.setBounds(478, 36, 26, 24);
    initBtn.setBounds(514, 36, 48, 24);
    renameBtn.setBounds(566, 36, 62, 24);
    saveBtn.setBounds(632, 36, 52, 24);

    /* Footer keyboard */
    int kbH = 112;
    keyboardBar.setBounds(0, h - kbH, w, kbH);

    /* Scrollable rack */
    viewport.setBounds(0, 69, w, h - 69 - kbH);
    int rackW = w - (viewport.isVerticalScrollBarShown() ? 14 : 12);
    layoutRack(juce::jmax(860, rackW));
}

void S2VaveAudioProcessorEditor::layoutRack(int rackW)
{
    rack.panels.clear();
    const int pad = 8;
    const int gap = 8;
    int col3 = (rackW - pad * 2 - gap * 2) / 3;
    int x0 = pad, x1 = pad + col3 + gap, x2 = pad + (col3 + gap) * 2;

    auto placeKnob = [](KnobItem* k, int x, int y, int kw, int kh) {
        if (!k) return;
        k->label->setBounds(x, y, kw, 13);
        k->slider->setBounds(x, y + 12, kw, kh - 12);
    };
    auto placeChoice = [](ChoiceItem* c, int x, int y, int cw, int ch) {
        if (!c) return;
        if (c->label) { c->label->setBounds(x, y, cw, 12); c->box->setBounds(x, y + 13, cw, ch); }
        else c->box->setBounds(x, y, cw, ch);
    };

    /* Row 1: OSC 1, OSC 2, FILTER */
    int r1y = 8, r1h = 178;
    rack.panels.push_back({{x0, r1y, col3, r1h}, "OSC 1 & SUB", S2Col::teal});
    rack.panels.push_back({{x1, r1y, col3, r1h}, "OSC 2 & MOD", S2Col::blue});
    rack.panels.push_back({{x2, r1y, col3, r1h}, "FILTER", S2Col::orange});

    {
        int kw = (col3 - 16) / 4;
        placeChoice(cRange, x0 + col3 - 78, r1y + 5, 70, 20);
        placeKnob(kSaw, x0 + 8, r1y + 28, kw, 66);
        placeKnob(kPulse, x0 + 8 + kw, r1y + 28, kw, 66);
        placeKnob(kPwm, x0 + 8 + kw * 2, r1y + 28, kw, 66);
        placeChoice(cPwmSrc, x0 + 10 + kw * 3, r1y + 38, kw - 4, 22);
        placeKnob(kSub, x0 + 8, r1y + 100, kw, 66);
        placeChoice(cSubType, x0 + 10 + kw, r1y + 110, kw - 4, 22);
        placeKnob(kNoise, x0 + 8 + kw * 2, r1y + 100, kw, 66);
        placeChoice(cNoiseMode, x0 + 10 + kw * 3, r1y + 100, kw - 4, 20);
        placeKnob(kFine, x0 + 8 + kw * 3, r1y + 132, kw, 42);
    }
    {
        int kw = (col3 - 16) / 4;
        tSync->btn->setBounds(x1 + col3 - 146, r1y + 5, 54, 20);
        placeChoice(cOsc2Wave, x1 + col3 - 86, r1y + 5, 78, 20);
        placeKnob(kOsc2Lvl, x1 + 8, r1y + 28, kw, 66);
        placeKnob(kOsc2Shape, x1 + 8 + kw, r1y + 28, kw, 66);
        placeKnob(kOsc2Semi, x1 + 8 + kw * 2, r1y + 28, kw, 66);
        placeKnob(kOsc2Det, x1 + 8 + kw * 3, r1y + 28, kw, 66);
        placeKnob(kFm, x1 + 8, r1y + 100, kw, 66);
        placeKnob(kRing, x1 + 8 + kw, r1y + 100, kw, 66);
        placeKnob(kSpread, x1 + 8 + kw * 2, r1y + 100, kw, 66);
        placeKnob(kDetune, x1 + 8 + kw * 3, r1y + 100, kw, 66);
    }
    {
        int kw = (col3 - 16) / 5;
        placeChoice(cFltColor, x2 + col3 - 82, r1y + 5, 74, 20);
        placeKnob(kCut, x2 + 8, r1y + 28, kw, 66);
        placeKnob(kReso, x2 + 8 + kw, r1y + 28, kw, 66);
        placeKnob(kFenv, x2 + 8 + kw * 2, r1y + 28, kw, 66);
        placeKnob(kKeyTrk, x2 + 8 + kw * 3, r1y + 28, kw, 66);
        placeKnob(kFltBend, x2 + 8 + kw * 4, r1y + 28, kw, 66);
        fltCurve.setBounds(x2 + 10, r1y + 102, col3 - 20, 68);
    }

    /* Row 2: ENV, LFO 1&2, FX */
    int r2y = r1y + r1h + gap, r2h = 256;
    rack.panels.push_back({{x0, r2y, col3, r2h}, "ENVELOPE (ADSR)", S2Col::teal});
    rack.panels.push_back({{x1, r2y, col3, r2h}, "LFO 1 & 2 (MOD)", S2Col::blue});
    rack.panels.push_back({{x2, r2y, col3, r2h}, "EFFECTS & PHASER", S2Col::orange});

    {
        int kw = (col3 - 16) / 4;
        placeChoice(cAmpMode, x0 + col3 - 134, r2y + 5, 58, 20);
        placeChoice(cEnvTrg, x0 + col3 - 72, r2y + 5, 64, 20);
        placeKnob(kAtt, x0 + 8, r2y + 30, kw, 70);
        placeKnob(kDec, x0 + 8 + kw, r2y + 30, kw, 70);
        placeKnob(kSus, x0 + 8 + kw * 2, r2y + 30, kw, 70);
        placeKnob(kRel, x0 + 8 + kw * 3, r2y + 30, kw, 70);
        envCurve.setBounds(x0 + 10, r2y + 110, col3 - 20, 136);
    }
    {
        int kw = (col3 - 16) / 5;
        placeChoice(cLfoWave, x1 + col3 - 78, r2y + 5, 70, 20);
        placeKnob(kLfoRate, x1 + 8, r2y + 28, kw, 64);
        placeKnob(kLfoPitch, x1 + 8 + kw, r2y + 28, kw, 64);
        placeKnob(kLfoFlt, x1 + 8 + kw * 2, r2y + 28, kw, 64);
        placeKnob(kLfoMod, x1 + 8 + kw * 3, r2y + 28, kw, 64);
        placeKnob(kOscBend, x1 + 8 + kw * 4, r2y + 28, kw, 64);

        int bw = (col3 - 24) / 3;
        tLfoSync->btn->setBounds(x1 + 8, r2y + 96, bw, 20);
        tLfoTrig->btn->setBounds(x1 + 12 + bw, r2y + 96, bw, 20);
        tLfoFast->btn->setBounds(x1 + 16 + bw * 2, r2y + 96, bw, 20);

        placeChoice(cMod2Wave, x1 + 8, r2y + 124, kw, 20);
        placeKnob(kMod2Rate, x1 + 8 + kw, r2y + 120, kw, 62);
        placeChoice(cMod2Tgt, x1 + 8 + kw * 2, r2y + 124, kw + 8, 20);
        placeKnob(kMod2Amt, x1 + 16 + kw * 3, r2y + 120, kw - 4, 62);
        placeChoice(cMod2Pol, x1 + 12 + kw * 4, r2y + 124, kw - 4, 20);
        lfoCurve.setBounds(x1 + 10, r2y + 188, col3 - 20, 60);
    }
    {
        int kw = (col3 - 16) / 5;
        ecoBtn.setBounds(x2 + col3 - 150, r2y + 5, 72, 20);
        placeChoice(cChoMode, x2 + col3 - 74, r2y + 5, 66, 20);
        placeKnob(kDlyTime, x2 + 8, r2y + 28, kw, 62);
        placeKnob(kDlyLvl, x2 + 8 + kw, r2y + 28, kw, 62);
        placeKnob(kDlyFb, x2 + 8 + kw * 2, r2y + 28, kw, 62);
        placeChoice(cDlySync, x2 + 10 + kw * 3, r2y + 44, kw - 2, 20);
        placeKnob(kRevTime, x2 + 8 + kw * 4, r2y + 28, kw, 62);

        placeKnob(kRevLvl, x2 + 8, r2y + 94, kw, 56);
        placeKnob(kRevPre, x2 + 8 + kw, r2y + 94, kw, 56);
        placeChoice(cRevType, x2 + 10 + kw * 2, r2y + 102, kw + 2, 20);
        placeChoice(cFxMode, x2 + 12 + kw * 3 + 2, r2y + 102, kw - 4, 20);
        placeKnob(kFxAmt, x2 + 8 + kw * 4, r2y + 94, kw, 56);

        placeKnob(kFxMix, x2 + 8, r2y + 150, kw, 50);
        placeChoice(cPhrType, x2 + 10 + kw, r2y + 158, kw + 4, 20);
        placeChoice(cPhrStage, x2 + 14 + kw * 2 + 4, r2y + 158, kw - 6, 20);
        placeKnob(kPhrMix, x2 + 8 + kw * 3 + 4, r2y + 150, kw - 2, 50);
        placeKnob(kPhrRate, x2 + 8 + kw * 4 + 2, r2y + 150, kw - 2, 50);

        int pw = (col3 - 16) / 4;
        placeKnob(kPhrMod, x2 + 8, r2y + 201, pw, 50);
        placeKnob(kPhrFb, x2 + 8 + pw, r2y + 201, pw, 50);
        placeKnob(kPhrFreq, x2 + 8 + pw * 2, r2y + 201, pw, 50);
        placeKnob(kPhrSpread, x2 + 8 + pw * 3, r2y + 201, pw, 50);
    }

    /* Row 3: OSC DRAW & OSC CHOP */
    int r3y = r2y + r2h + gap, r3h = 112;
    int col2 = (rackW - pad * 2 - gap) / 2;
    rack.panels.push_back({{x0, r3y, col2, r3h}, "OSC DRAW (16-STEP WAVE)", S2Col::teal});
    rack.panels.push_back({{x0 + col2 + gap, r3y, col2, r3h}, "OSC CHOP (HARMONIC MASK)", S2Col::orange});
    {
        placeChoice(cDrawSw, x0 + 180, r3y + 5, 74, 20);
        placeKnob(kDrawMult, x0 + 262, r3y + 4, 52, 46);
        drawSaw.setBounds(x0 + col2 - 208, r3y + 6, 38, 20);
        drawSqr.setBounds(x0 + col2 - 167, r3y + 6, 38, 20);
        drawTri.setBounds(x0 + col2 - 126, r3y + 6, 38, 20);
        drawRnd.setBounds(x0 + col2 - 85, r3y + 6, 38, 20);
        drawClr.setBounds(x0 + col2 - 44, r3y + 6, 38, 20);
        drawComp.setBounds(x0 + 8, r3y + 50, col2 - 16, 54);
    }
    {
        int cx = x0 + col2 + gap;
        chopTgtBox.setBounds(cx + 190, r3y + 5, 68, 20);
        placeKnob(kChopOvtn, cx + 264, r3y + 4, 52, 46);
        placeKnob(kChopComb, cx + 318, r3y + 4, 52, 46);
        chopAll.setBounds(cx + col2 - 208, r3y + 6, 38, 20);
        chopAlt.setBounds(cx + col2 - 167, r3y + 6, 38, 20);
        chopOdd.setBounds(cx + col2 - 126, r3y + 6, 38, 20);
        chopQtr.setBounds(cx + col2 - 85, r3y + 6, 38, 20);
        chopClr.setBounds(cx + col2 - 44, r3y + 6, 38, 20);
        chopComp.setBounds(cx + 8, r3y + 50, col2 - 16, 54);
    }

    /* Row 4: STEP SEQUENCER */
    int r4y = r3y + r3h + gap, r4h = 136;
    seqPanel.setBounds(pad, r4y, rackW - pad * 2, r4h);

    /* Row 5: PATCH, SEQ & FM-1 SYNC */
    int r5y = r4y + r4h + gap, r5h = 56;
    rack.panels.push_back({{pad, r5y, rackW - pad * 2, r5h}, "PATCH, SEQUENCE & FM-1 SYNC", S2Col::teal});
    int bx = pad + 10, by = r5y + 26, bh = 22;
    auto placeBtn = [&](juce::TextButton& b, int bw) { b.setBounds(bx, by, bw, bh); bx += bw + 4; };
    placeBtn(fxpSaveBtn, 66); placeBtn(fxbSaveBtn, 66); placeBtn(fxLoadBtn, 72);
    placeBtn(fm1GrabBtn, 68); placeBtn(fm1SendBtn, 68); placeBtn(fm1GrabAllBtn, 64); placeBtn(fm1SendAllBtn, 64);
    placeBtn(seqGrabBtn, 66); placeBtn(seqSendBtn, 66); placeBtn(seqSaveBtn, 78); placeBtn(seqLoadBtn, 78); placeBtn(midExpBtn, 78);
    ioStatusLbl.setBounds(bx, by, juce::jmax(80, rackW - pad - 10 - bx), bh);

    rack.setSize(rackW, r5y + r5h + pad);
}

void S2VaveAudioProcessorEditor::refreshHeader()
{
    int slot = proc.getCurrentProgram();
    juce::String nm = proc.getLiveName();
    segDisplay.setText(" " + juce::String(slot + 1).paddedLeft('0', 3) + ": " + nm, juce::dontSendNotification);
    presetBox.setSelectedId(slot + 1, juce::dontSendNotification);
    for (int i = 0; i < S2_NPROG; ++i)
        presetBox.changeItemText(i + 1, proc.getProgramName(i));

    if (auto* prm = proc.apvts.getRawParameterValue("transpose"))
    {
        int st = juce::roundToInt(prm->load());
        transpLbl.setText((st > 0 ? "+" : "") + juce::String(st) + " ST", juce::dontSendNotification);
    }
    bool eco = proc.getEcoMode();
    ecoBtn.setToggleState(eco, juce::dontSendNotification);
    ecoBtn.setButtonText(eco ? "ECO MODE" : "HQ MODE");
    bool run = proc.getSeqRunning();
    playBtn.setToggleState(run, juce::dontSendNotification);
    playBtn.setButtonText(run ? "STOP" : "PLAY");
    ioStatusLbl.setText(proc.getStatusText(), juce::dontSendNotification);
    drawComp.repaint();
    chopComp.repaint();
    refreshUnisonControls();
}

void S2VaveAudioProcessorEditor::refreshUnisonControls()
{
    bool freeOn = uniFreeBtn.getToggleState();
    uniFreeBtn.setButtonText(freeOn ? "FREE" : "SYNC");
    float a = (uniVoicesBox.getSelectedId() > 1) ? 1.0f : 0.45f;
    uniDetLbl.setAlpha(a);
    uniDetSlider.setAlpha(a);
    uniSprLbl.setAlpha(a);
    uniSprSlider.setAlpha(a);
    uniFreeBtn.setAlpha(a);
}

void S2VaveAudioProcessorEditor::timerCallback()
{
    refreshUnisonControls();
    if (proc.consumeParamsNeedSync())
        proc.syncParamsFromEngine();
    if (proc.uiNeedsRefresh.exchange(false))
    {
        refreshHeader();
        seqPanel.refreshFromEngine();
    }
    if (auto* prm = proc.apvts.getRawParameterValue("transpose"))
    {
        int st = juce::roundToInt(prm->load());
        transpLbl.setText((st > 0 ? "+" : "") + juce::String(st) + " ST", juce::dontSendNotification);
    }
    fltCurve.repaint();
    envCurve.repaint();
    lfoCurve.repaint();
    seqPanel.repaint();
    keyboardBar.syncFromEngine();
}
