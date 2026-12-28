/* SPDX-License-Identifier: GPL-3.0-only */
#include "PluginProcessor.h"
#include "PluginEditor.h"

void S2VaveAudioProcessor::writeBE32(uint8_t* p, uint32_t v)
{
    p[0] = static_cast<uint8_t>(v >> 24);
    p[1] = static_cast<uint8_t>(v >> 16);
    p[2] = static_cast<uint8_t>(v >> 8);
    p[3] = static_cast<uint8_t>(v);
}

uint32_t S2VaveAudioProcessor::readBE32(const uint8_t* p)
{
    return (static_cast<uint32_t>(p[0]) << 24) |
           (static_cast<uint32_t>(p[1]) << 16) |
           (static_cast<uint32_t>(p[2]) << 8) |
           static_cast<uint32_t>(p[3]);
}

juce::AudioProcessorValueTreeState::ParameterLayout
S2VaveAudioProcessor::createParameterLayout(s2_ctx_t* ctx, std::vector<juce::String>& outIds)
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    outIds.clear();
    int n = s2_param_count();
    for (int i = 0; i < n; ++i)
    {
        s2_param_info_t meta{};
        if (!s2_param_meta(i, &meta)) continue;

        juce::String pid(meta.id);
        juce::String pname(meta.name);
        outIds.push_back(pid);

        if (meta.choices && meta.n_choices > 1)
        {
            juce::StringArray choices;
            for (int k = 0; k < meta.n_choices; ++k)
                choices.add(meta.choices[k] ? meta.choices[k] : "");
            int defIdx = juce::jlimit(0, meta.n_choices - 1, juce::roundToInt(meta.def_v - meta.min_v));
            layout.add(std::make_unique<juce::AudioParameterChoice>(
                juce::ParameterID{pid, 1}, pname, choices, defIdx));
        }
        else if (meta.steps > 1 && meta.max_v > meta.min_v)
        {
            float step = (meta.max_v - meta.min_v) / static_cast<float>(meta.steps - 1);
            juce::NormalisableRange<float> range(meta.min_v, meta.max_v, step);
            juce::String unit(meta.unit ? meta.unit : "");
            int idx = i;
            layout.add(std::make_unique<juce::AudioParameterFloat>(
                juce::ParameterID{pid, 1}, pname, range, meta.def_v,
                juce::AudioParameterFloatAttributes().withLabel(unit)
                    .withStringFromValueFunction([ctx, idx](float v, int) {
                        char buf[32]{};
                        s2_param_format(ctx, idx, v, buf, static_cast<int>(sizeof buf));
                        return juce::String(buf);
                    })));
        }
        else
        {
            layout.add(std::make_unique<juce::AudioParameterFloat>(
                juce::ParameterID{pid, 1}, pname,
                juce::NormalisableRange<float>(meta.min_v, meta.max_v + 1.0f, 1.0f),
                meta.def_v));
        }
    }

    /* Native VST3 Multi-Engine Unison Stack parameters (intentionally NOT pushed to paramIds) */
    layout.add(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID{"uni_voices", 1}, "Unison Copies",
        juce::StringArray{"1x", "2x", "3x", "4x"}, 0));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"uni_detune", 1}, "Unison Detune",
        juce::NormalisableRange<float>(0.0f, 50.0f, 0.5f), 15.0f,
        juce::AudioParameterFloatAttributes().withLabel("ct")
            .withStringFromValueFunction([](float v, int) {
                return juce::String(v, 1) + "ct";
            })));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"uni_spread", 1}, "Unison Spread",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f), 75.0f,
        juce::AudioParameterFloatAttributes().withLabel("%")
            .withStringFromValueFunction([](float v, int) {
                return juce::String(juce::roundToInt(v)) + "%";
            })));
    layout.add(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID{"uni_free", 1}, "Unison Free Phase", true));

    return layout;
}

S2VaveAudioProcessor::S2VaveAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      eng(48000.0f),
      apvts(*this, nullptr, "S2VAVE_STATE", createParameterLayout(eng.ctx, paramIds)),
      fm1(*this)
{
    rawParams.reserve(paramIds.size());
    lastParamVals.resize(paramIds.size(), -99999.0f);
    for (auto& id : paramIds)
        rawParams.push_back(apvts.getRawParameterValue(id));

    pUniVoices = apvts.getRawParameterValue("uni_voices");
    pUniDetune = apvts.getRawParameterValue("uni_detune");
    pUniSpread = apvts.getRawParameterValue("uni_spread");
    pUniFree   = apvts.getRawParameterValue("uni_free");
    uniBufL.assign(4096, 0.0f);
    uniBufR.assign(4096, 0.0f);

    fm1.setStatusCallback([this](const juce::String& s) { setStatusText(s); });
    loadBankQuietly();
    syncParamsFromEngine();
}

S2VaveAudioProcessor::~S2VaveAudioProcessor()
{
    const juce::ScopedLock sl(engineLock);
    for (auto*& c : uniCtx)
    {
        if (c) { s2_destroy(c); c = nullptr; }
    }
    activeUnisonCount = 1;
}

void S2VaveAudioProcessor::syncUnisonCopy(int copyIdx)
{
    if (copyIdx <= 0 || copyIdx >= kMaxUnison) return;
    s2_ctx_t* dst = uniCtx[static_cast<size_t>(copyIdx - 1)];
    if (!dst) return;

    uint8_t rec[S2_IO_REC];
    s2_pack_io_rec(eng.ctx, rec, S2_LIVE_SLOT);
    s2_unpack_io_rec(dst, rec, 1);

    int16_t draw[16]{};
    uint16_t chop[4]{};
    s2_get_draw(eng.ctx, draw);
    s2_set_draw(dst, draw);
    s2_get_chop(eng.ctx, chop);
    for (int t = 0; t < 4; ++t) s2_set_chop(dst, t, chop[t]);

    s2_set_eco(dst, s2_get_eco(eng.ctx));
    s2_set_tempo(dst, s2_get_tempo(eng.ctx));

    for (const char* pid : {"arp_on", "arp_hold", "arp_mode", "arp_rate"})
    {
        int idx = s2_param_by_id(pid);
        if (idx >= 0) s2_param_set(dst, idx, s2_param_get(eng.ctx, idx));
    }

    int patSz = s2_seq_sizeof();
    std::vector<uint8_t> patBuf(static_cast<size_t>(patSz));
    if (s2_seq_get_bytes(eng.ctx, patBuf.data(), patSz) > 0)
        s2_seq_set_bytes(dst, patBuf.data(), patSz);
    s2_set_seq_running(dst, s2_get_seq_running(eng.ctx));
}

void S2VaveAudioProcessor::applyUnisonTuningAndDesync(float detuneCents, bool freePhase)
{
    int n = activeUnisonCount;
    bool modeChanged = (lastUniFree != (freePhase ? 1 : 0));
    if (n <= 1)
    {
        s2_set_detune_cents(eng.ctx, 0.0f);
        if (modeChanged || lastUniFree != 0)
            s2_apply_desync(eng.ctx, 0, 0);
    }
    else
    {
        for (int k = 0; k < n; ++k)
        {
            s2_ctx_t* c = (k == 0) ? eng.ctx : uniCtx[static_cast<size_t>(k - 1)];
            if (!c) continue;
            float norm = (2.0f * static_cast<float>(k) / static_cast<float>(n - 1)) - 1.0f;
            s2_set_detune_cents(c, norm * detuneCents);
            if (modeChanged)
                s2_apply_desync(c, k, freePhase ? 1 : 0);
        }
    }
    lastUniDetune = detuneCents;
    lastUniFree = freePhase ? 1 : 0;
}

void S2VaveAudioProcessor::syncAllUnisonCopies()
{
    for (int k = 1; k < activeUnisonCount; ++k)
        syncUnisonCopy(k);
    lastUniFree = -1;
    float det = pUniDetune ? pUniDetune->load() : 15.0f;
    bool freePh = pUniFree ? (pUniFree->load() >= 0.5f) : true;
    applyUnisonTuningAndDesync(det, freePh);
}

void S2VaveAudioProcessor::ensureUnisonCount(int wantCount)
{
    wantCount = juce::jlimit(1, kMaxUnison, wantCount);
    if (wantCount == activeUnisonCount) return;

    int prev = activeUnisonCount;
    int actual = 1;
    for (int k = 1; k < wantCount; ++k)
    {
        auto& slot = uniCtx[static_cast<size_t>(k - 1)];
        if (!slot)
            slot = s2_create_exclusive(curSampleRate);
        if (!slot) break;
        actual = k + 1;
    }
    for (int k = actual; k < kMaxUnison; ++k)
    {
        auto& slot = uniCtx[static_cast<size_t>(k - 1)];
        if (slot)
        {
            s2_destroy(slot);
            slot = nullptr;
        }
    }
    activeUnisonCount = actual;

    float det = pUniDetune ? pUniDetune->load() : 15.0f;
    bool freePh = pUniFree ? (pUniFree->load() >= 0.5f) : true;
    for (int k = prev; k < activeUnisonCount; ++k)
    {
        syncUnisonCopy(k);
        if (auto* c = uniCtx[static_cast<size_t>(k - 1)])
            s2_apply_desync(c, k, freePh ? 1 : 0);
    }
    lastUniFree = -1;
    applyUnisonTuningAndDesync(det, freePh);
}

void S2VaveAudioProcessor::renderStacked(float* outL, float* outR, int frames, float spread01)
{
    int n = activeUnisonCount;
    if (n <= 1)
    {
        s2_render(eng.ctx, outL, outR, frames);
        return;
    }

    int cap = static_cast<int>(uniBufL.size());
    if (cap <= 0)
    {
        s2_render(eng.ctx, outL, outR, frames);
        return;
    }

    constexpr float kQuarterPi = 0.7853981633974483f;
    constexpr float kSqrt2 = 1.4142135623730951f;
    float gain = 1.0f / std::sqrt(static_cast<float>(n));

    int pos = 0;
    while (pos < frames)
    {
        int chunk = juce::jmin(cap, frames - pos);
        float* dL = outL + pos;
        float* dR = outR + pos;
        std::fill_n(dL, chunk, 0.0f);
        std::fill_n(dR, chunk, 0.0f);

        for (int k = 0; k < n; ++k)
        {
            s2_ctx_t* c = (k == 0) ? eng.ctx : uniCtx[static_cast<size_t>(k - 1)];
            if (!c) continue;
            s2_render(c, uniBufL.data(), uniBufR.data(), chunk);

            float pan = ((2.0f * static_cast<float>(k) / static_cast<float>(n - 1)) - 1.0f) * spread01;
            float ap = std::fabs(pan);
            float ang = (pan + 1.0f) * kQuarterPi;
            float panL = std::cos(ang) * kSqrt2 * gain;
            float panR = std::sin(ang) * kSqrt2 * gain;

            for (int i = 0; i < chunk; ++i)
            {
                float l = uniBufL[static_cast<size_t>(i)];
                float r = uniBufR[static_cast<size_t>(i)];
                float m = 0.5f * (l + r);
                float srcL = l * (1.0f - ap) + m * ap;
                float srcR = r * (1.0f - ap) + m * ap;
                dL[i] += srcL * panL;
                dR[i] += srcR * panR;
            }
        }

        for (int i = 0; i < chunk; ++i)
        {
            float l = dL[i], r = dR[i];
            float ml = std::fabs(l), mr = std::fabs(r);
            if (ml > 0.95f) dL[i] = (l < 0.0f ? -1.0f : 1.0f) * (0.95f + 0.05f * std::tanh((ml - 0.95f) / 0.05f));
            if (mr > 0.95f) dR[i] = (r < 0.0f ? -1.0f : 1.0f) * (0.95f + 0.05f * std::tanh((mr - 0.95f) / 0.05f));
        }

        pos += chunk;
    }
}

juce::File S2VaveAudioProcessor::getBankFile() const
{
    return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
        .getChildFile("S1Vave")
        .getChildFile("s1vave_bank.fxb");
}

void S2VaveAudioProcessor::saveBankQuietly()
{
    auto f = getBankFile();
    f.getParentDirectory().createDirectory();
    saveFxbToFile(f);
}

void S2VaveAudioProcessor::loadBankQuietly()
{
    auto f = getBankFile();
    if (f.existsAsFile())
    {
        loadFxpOrFxbFile(f);
        return;
    }
    auto legacy = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
        .getChildFile("S2Vave")
        .getChildFile("s2vave_bank.fxb");
    if (legacy.existsAsFile())
        loadFxpOrFxbFile(legacy);
}

juce::String S2VaveAudioProcessor::getStatusText()
{
    const juce::ScopedLock sl(statusLock);
    return statusText;
}

void S2VaveAudioProcessor::setStatusText(const juce::String& text)
{
    {
        const juce::ScopedLock sl(statusLock);
        statusText = text;
    }
    uiNeedsRefresh.store(true);
}

void S2VaveAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    const juce::ScopedLock sl(engineLock);
    curSampleRate = static_cast<float>(sampleRate);
    size_t bufLen = static_cast<size_t>(juce::jmax(samplesPerBlock, 4096));
    uniBufL.assign(bufLen, 0.0f);
    uniBufR.assign(bufLen, 0.0f);
    s2_set_sample_rate(eng.ctx, curSampleRate);
    for (int k = 1; k < activeUnisonCount; ++k)
    {
        if (auto* c = uniCtx[static_cast<size_t>(k - 1)])
            s2_set_sample_rate(c, curSampleRate);
    }
    lastUniFree = -1;
    applyUnisonTuningAndDesync(pUniDetune ? pUniDetune->load() : 15.0f,
                               pUniFree ? (pUniFree->load() >= 0.5f) : true);
    for (size_t i = 0; i < rawParams.size(); ++i)
        lastParamVals[i] = rawParams[i] ? rawParams[i]->load() : 0.0f;
}

void S2VaveAudioProcessor::releaseResources()
{
}

bool S2VaveAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void S2VaveAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    int numSamples = buffer.getNumSamples();
    if (numSamples <= 0) return;

    const juce::ScopedLock sl(engineLock);

    /* Unison stack parameters */
    int wantVoices = pUniVoices ? (1 + juce::jlimit(0, kMaxUnison - 1, juce::roundToInt(pUniVoices->load()))) : 1;
    float uniDet = pUniDetune ? pUniDetune->load() : 15.0f;
    float uniSpr = pUniSpread ? (pUniSpread->load() * 0.01f) : 0.75f;
    bool uniFree = pUniFree ? (pUniFree->load() >= 0.5f) : true;
    if (wantVoices != activeUnisonCount)
        ensureUnisonCount(wantVoices);
    else if (std::fabs(uniDet - lastUniDetune) > 1e-4f || (uniFree ? 1 : 0) != lastUniFree)
        applyUnisonTuningAndDesync(uniDet, uniFree);

    /* Host tempo sync */
    if (auto* ph = getPlayHead())
    {
        if (auto pos = ph->getPosition())
        {
            if (auto bpm = pos->getBpm())
            {
                int pl = pos->getIsPlaying() ? 1 : 0;
                float b = static_cast<float>(*bpm);
                s2_set_transport(eng.ctx, pl, b);
                for (int k = 1; k < activeUnisonCount; ++k)
                    if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_set_transport(c, pl, b);
            }
        }
    }

    /* Pull APVTS parameter changes into C engine */
    if (!suppressApvtsSync.load())
    {
        for (size_t i = 0; i < rawParams.size(); ++i)
        {
            float v = rawParams[i]->load();
            if (std::fabs(v - lastParamVals[i]) > 1e-4f)
            {
                lastParamVals[i] = v;
                s2_param_set(eng.ctx, static_cast<int>(i), v);
                if (i == 0)
                {
                    if (activeUnisonCount > 1) syncAllUnisonCopies();
                    uiNeedsRefresh.store(true);
                }
                else
                {
                    for (int k = 1; k < activeUnisonCount; ++k)
                        if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_param_set(c, static_cast<int>(i), v);
                }
                const auto& pid = paramIds[i];
                if (pid == "phaser_type" || pid == "phaser_fb" || pid == "phaser_freq" ||
                    pid == "phaser_spread" || pid == "phaser_stage")
                    paramsNeedSync.store(true);
            }
        }
    }

    /* Feed UI keyboard state events into MIDI buffer */
    keyboardState.processNextMidiBuffer(midiMessages, 0, numSamples, true);

    /* Process MIDI sample-accurately */
    float* outL = buffer.getWritePointer(0);
    float* outR = buffer.getNumChannels() > 1 ? buffer.getWritePointer(1) : outL;
    int pos = 0;
    for (const auto meta : midiMessages)
    {
        int evPos = juce::jlimit(0, numSamples, meta.samplePosition);
        if (evPos > pos)
        {
            renderStacked(outL + pos, outR + pos, evPos - pos, uniSpr);
            pos = evPos;
        }
        auto msg = meta.getMessage();
        if (msg.isNoteOn())
        {
            int note = msg.getNoteNumber();
            int vel = juce::jlimit(1, 127, static_cast<int>(msg.getVelocity()));
            s2_note(eng.ctx, 1, note, vel);
            for (int k = 1; k < activeUnisonCount; ++k)
                if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_note(c, 1, note, vel);
            if (seqRecArmed.load())
                s2_seq_record_note(eng.ctx, seqActiveTrk.load(), note, vel);
        }
        else if (msg.isNoteOff())
        {
            int note = msg.getNoteNumber();
            s2_note(eng.ctx, 0, note, 0);
            for (int k = 1; k < activeUnisonCount; ++k)
                if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_note(c, 0, note, 0);
        }
        else if (msg.isPitchWheel())
        {
            int pw = msg.getPitchWheelValue();
            s2_pitch_bend(eng.ctx, pw);
            for (int k = 1; k < activeUnisonCount; ++k)
                if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_pitch_bend(c, pw);
        }
        else if (msg.isController())
        {
            int cc = msg.getControllerNumber();
            int cv = msg.getControllerValue();
            s2_cc(eng.ctx, cc, cv);
            for (int k = 1; k < activeUnisonCount; ++k)
                if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_cc(c, cc, cv);
            uiNeedsRefresh.store(true);
        }
        else if (msg.isProgramChange())
        {
            s2_load_prog(eng.ctx, msg.getProgramChangeNumber());
            if (activeUnisonCount > 1) syncAllUnisonCopies();
            uiNeedsRefresh.store(true);
        }
        else if (msg.isAllNotesOff() || msg.isAllSoundOff())
        {
            s2_panic(eng.ctx);
            for (int k = 1; k < activeUnisonCount; ++k)
                if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_panic(c);
        }
    }
    if (pos < numSamples)
        renderStacked(outL + pos, outR + pos, numSamples - pos, uniSpr);
}

void S2VaveAudioProcessor::syncParamsFromEngine()
{
    suppressApvtsSync.store(true);
    int n = static_cast<int>(paramIds.size());
    for (int i = 0; i < n; ++i)
    {
        if (auto* p = apvts.getParameter(paramIds[static_cast<size_t>(i)]))
        {
            float v = 0.0f;
            {
                const juce::ScopedLock sl(engineLock);
                v = s2_param_get(eng.ctx, i);
            }
            float norm = p->convertTo0to1(v);
            p->setValueNotifyingHost(norm);
            lastParamVals[static_cast<size_t>(i)] = rawParams[static_cast<size_t>(i)]->load();
        }
    }
    suppressApvtsSync.store(false);
    uiNeedsRefresh.store(true);
}

int S2VaveAudioProcessor::getCurrentProgram()
{
    const juce::ScopedLock sl(engineLock);
    return s2_get_prog(eng.ctx);
}

void S2VaveAudioProcessor::setCurrentProgram(int index)
{
    loadProgram(index);
}

const juce::String S2VaveAudioProcessor::getProgramName(int index)
{
    char nm[10]{};
    const juce::ScopedLock sl(engineLock);
    s2_get_prog_name(eng.ctx, index, nm);
    return juce::String(index + 1).paddedLeft('0', 3) + ": " + juce::String::fromUTF8(nm[0] ? nm : "INIT");
}

void S2VaveAudioProcessor::changeProgramName(int index, const juce::String& newName)
{
    if (index == getCurrentProgram())
        renameLivePatch(newName);
}

void S2VaveAudioProcessor::loadProgram(int slot)
{
    {
        const juce::ScopedLock sl(engineLock);
        s2_load_prog(eng.ctx, slot);
        if (activeUnisonCount > 1) syncAllUnisonCopies();
    }
    syncParamsFromEngine();
}

void S2VaveAudioProcessor::saveProgram(int slot)
{
    {
        const juce::ScopedLock sl(engineLock);
        s2_save_prog(eng.ctx, slot);
    }
    saveBankQuietly();
    setStatusText("SAVED SLOT " + juce::String(slot + 1));
}

void S2VaveAudioProcessor::initLivePatch()
{
    {
        const juce::ScopedLock sl(engineLock);
        s2_init_live(eng.ctx);
        if (activeUnisonCount > 1) syncAllUnisonCopies();
    }
    syncParamsFromEngine();
    setStatusText("INIT PATCH");
}

void S2VaveAudioProcessor::randomizeLivePatch()
{
    {
        const juce::ScopedLock sl(engineLock);
        s2_randomize_live(eng.ctx);
        if (activeUnisonCount > 1) syncAllUnisonCopies();
    }
    syncParamsFromEngine();
    setStatusText("RANDOMIZED");
}

void S2VaveAudioProcessor::mutateLivePatch()
{
    {
        const juce::ScopedLock sl(engineLock);
        s2_mutate_live(eng.ctx);
        if (activeUnisonCount > 1) syncAllUnisonCopies();
    }
    syncParamsFromEngine();
    setStatusText("MUTATED");
}

void S2VaveAudioProcessor::renameLivePatch(const juce::String& name)
{
    {
        const juce::ScopedLock sl(engineLock);
        s2_rename_live(eng.ctx, name.toRawUTF8());
    }
    uiNeedsRefresh.store(true);
}

juce::String S2VaveAudioProcessor::getLiveName()
{
    char nm[10]{};
    const juce::ScopedLock sl(engineLock);
    s2_get_live_name(eng.ctx, nm);
    return juce::String::fromUTF8(nm[0] ? nm : "INIT");
}

bool S2VaveAudioProcessor::getSeqRunning()
{
    const juce::ScopedLock sl(engineLock);
    return s2_get_seq_running(eng.ctx) != 0;
}

void S2VaveAudioProcessor::setSeqRunning(bool run)
{
    const juce::ScopedLock sl(engineLock);
    s2_set_seq_running(eng.ctx, run ? 1 : 0);
    for (int k = 1; k < activeUnisonCount; ++k)
        if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_set_seq_running(c, run ? 1 : 0);
}

void S2VaveAudioProcessor::reloadCurrentProgram()
{
    loadProgram(getCurrentProgram());
}

void S2VaveAudioProcessor::packIoRec(uint8_t out[S2_IO_REC], int slot)
{
    const juce::ScopedLock sl(engineLock);
    s2_pack_io_rec(eng.ctx, out, slot);
}

void S2VaveAudioProcessor::applyIoRec(const uint8_t in[S2_IO_REC], bool asLive)
{
    {
        const juce::ScopedLock sl(engineLock);
        s2_unpack_io_rec(eng.ctx, in, asLive ? 1 : 0);
        if (asLive && activeUnisonCount > 1) syncAllUnisonCopies();
    }
    if (asLive)
    {
        uiNeedsRefresh.store(true);
        juce::MessageManager::callAsync([this] { syncParamsFromEngine(); });
    }
    else
    {
        uiNeedsRefresh.store(true);
    }
}

bool S2VaveAudioProcessor::copyPatternBytes(uint8_t* dst, int cap)
{
    const juce::ScopedLock sl(engineLock);
    return s2_seq_get_bytes(eng.ctx, dst, cap) > 0;
}

bool S2VaveAudioProcessor::applyPatternBytes(const uint8_t* src, int len)
{
    int rc;
    {
        const juce::ScopedLock sl(engineLock);
        rc = s2_seq_set_bytes(eng.ctx, src, len);
        if (rc == 0)
            for (int k = 1; k < activeUnisonCount; ++k)
                if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_seq_set_bytes(c, src, len);
    }
    if (rc == 0) uiNeedsRefresh.store(true);
    return rc == 0;
}

void S2VaveAudioProcessor::getDrawTable(int16_t out[16])
{
    const juce::ScopedLock sl(engineLock);
    s2_get_draw(eng.ctx, out);
}
void S2VaveAudioProcessor::setDrawTable(const int16_t in[16])
{
    const juce::ScopedLock sl(engineLock);
    s2_set_draw(eng.ctx, in);
    for (int k = 1; k < activeUnisonCount; ++k)
        if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_set_draw(c, in);
}
void S2VaveAudioProcessor::getChopMasks(uint16_t out[4])
{
    const juce::ScopedLock sl(engineLock);
    s2_get_chop(eng.ctx, out);
}
void S2VaveAudioProcessor::setChopMask(int target, uint16_t mask)
{
    const juce::ScopedLock sl(engineLock);
    s2_set_chop(eng.ctx, target, mask);
    for (int k = 1; k < activeUnisonCount; ++k)
        if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_set_chop(c, target, mask);
}

void S2VaveAudioProcessor::getSeqPlayhead(int& posA, int& posB, bool& running)
{
    int r = 0;
    s2_seq_get_playhead(eng.ctx, &posA, &posB, &r);
    running = r != 0;
}
s2_trk_info_t S2VaveAudioProcessor::getSeqTrack(int trk)
{
    s2_trk_info_t t{};
    const juce::ScopedLock sl(engineLock);
    s2_seq_get_track(eng.ctx, trk, &t);
    return t;
}
void S2VaveAudioProcessor::setSeqTrack(int trk, int len, int div, int swing, int transp, int mute)
{
    const juce::ScopedLock sl(engineLock);
    s2_seq_set_track(eng.ctx, trk, len, div, swing, transp, mute);
    for (int k = 1; k < activeUnisonCount; ++k)
        if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_seq_set_track(c, trk, len, div, swing, transp, mute);
}
s2_step_info_t S2VaveAudioProcessor::getSeqStep(int trk, int step)
{
    s2_step_info_t s{};
    const juce::ScopedLock sl(engineLock);
    s2_seq_get_step(eng.ctx, trk, step, &s);
    return s;
}
void S2VaveAudioProcessor::setSeqStep(int trk, int step, const s2_step_info_t& st)
{
    const juce::ScopedLock sl(engineLock);
    s2_seq_set_step(eng.ctx, trk, step, &st);
    for (int k = 1; k < activeUnisonCount; ++k)
        if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_seq_set_step(c, trk, step, &st);
}
void S2VaveAudioProcessor::clearSeq(int mode)
{
    const juce::ScopedLock sl(engineLock);
    s2_seq_clear(eng.ctx, mode);
    for (int k = 1; k < activeUnisonCount; ++k)
        if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_seq_clear(c, mode);
    uiNeedsRefresh.store(true);
}
int S2VaveAudioProcessor::getSeqSlot()
{
    const juce::ScopedLock sl(engineLock);
    return s2_seq_get_slot(eng.ctx);
}
void S2VaveAudioProcessor::selectSeqSlot(int slot)
{
    const juce::ScopedLock sl(engineLock);
    s2_seq_select_slot(eng.ctx, slot);
    for (int k = 1; k < activeUnisonCount; ++k)
        if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_seq_select_slot(c, slot);
    uiNeedsRefresh.store(true);
}

int S2VaveAudioProcessor::getFilterCurve(float* pts, int maxN)
{
    const juce::ScopedLock sl(engineLock);
    return s2_curve_filter(eng.ctx, pts, maxN);
}
int S2VaveAudioProcessor::getEnvCurve(float* pts, int maxN)
{
    const juce::ScopedLock sl(engineLock);
    return s2_curve_env(eng.ctx, pts, maxN);
}
int S2VaveAudioProcessor::getLfoCurve(float* pts, int maxN)
{
    const juce::ScopedLock sl(engineLock);
    return s2_curve_lfo(eng.ctx, pts, maxN);
}
bool S2VaveAudioProcessor::getEcoMode() { return s2_get_eco(eng.ctx) != 0; }
void S2VaveAudioProcessor::setEcoMode(bool eco)
{
    const juce::ScopedLock sl(engineLock);
    s2_set_eco(eng.ctx, eco ? 1 : 0);
    for (int k = 1; k < activeUnisonCount; ++k)
        if (auto* c = uniCtx[static_cast<size_t>(k - 1)]) s2_set_eco(c, eco ? 1 : 0);
}

/* ---- State Information (DAW Project Recall) ---- */
static constexpr uint32_t kStateMagic = 0x31563253u; /* "S2V1" */
static constexpr uint32_t kUniMagic   = 0x31494E55u; /* "UNI1" */

void S2VaveAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    const juce::ScopedLock sl(engineLock);
    uint8_t rec[S2_IO_REC];
    s2_pack_io_rec(eng.ctx, rec, S2_LIVE_SLOT);
    int patSz = s2_seq_sizeof();
    std::vector<uint8_t> patBuf(static_cast<size_t>(patSz));
    s2_seq_get_bytes(eng.ctx, patBuf.data(), patSz);

    juce::MemoryOutputStream mos(destData, false);
    mos.writeInt(static_cast<int>(kStateMagic));
    mos.writeInt(s2_get_prog(eng.ctx));
    mos.writeInt(s2_get_eco(eng.ctx));
    mos.writeInt(s2_seq_get_slot(eng.ctx));
    mos.write(rec, S2_IO_REC);
    mos.writeInt(patSz);
    mos.write(patBuf.data(), static_cast<size_t>(patSz));

    /* Optional trailing unison stack block (backward compatible) */
    int uv = pUniVoices ? (1 + juce::jlimit(0, kMaxUnison - 1, juce::roundToInt(pUniVoices->load()))) : 1;
    float udet = pUniDetune ? pUniDetune->load() : 15.0f;
    float uspr = pUniSpread ? pUniSpread->load() : 75.0f;
    int ufree = (pUniFree && pUniFree->load() >= 0.5f) ? 1 : 0;
    mos.writeInt(static_cast<int>(kUniMagic));
    mos.writeInt(uv);
    mos.writeFloat(udet);
    mos.writeFloat(uspr);
    mos.writeInt(ufree);
}

void S2VaveAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (!data || sizeInBytes < 16 + S2_IO_REC) return;
    juce::MemoryInputStream mis(data, static_cast<size_t>(sizeInBytes), false);
    if (static_cast<uint32_t>(mis.readInt()) != kStateMagic) return;
    int slot = mis.readInt();
    int eco = mis.readInt();
    int pslot = mis.readInt();
    uint8_t rec[S2_IO_REC];
    if (mis.read(rec, S2_IO_REC) != S2_IO_REC) return;
    int patSz = mis.readInt();
    std::vector<uint8_t> patBuf;
    if (patSz > 0 && patSz <= mis.getNumBytesRemaining())
    {
        patBuf.resize(static_cast<size_t>(patSz));
        mis.read(patBuf.data(), static_cast<size_t>(patSz));
    }

    int uv = 1, ufree = 1;
    float udet = 15.0f, uspr = 75.0f;
    if (mis.getNumBytesRemaining() >= 20)
    {
        uint32_t um = static_cast<uint32_t>(mis.readInt());
        if (um == kUniMagic)
        {
            uv = juce::jlimit(1, kMaxUnison, mis.readInt());
            udet = juce::jlimit(0.0f, 50.0f, mis.readFloat());
            uspr = juce::jlimit(0.0f, 100.0f, mis.readFloat());
            ufree = mis.readInt() ? 1 : 0;
        }
    }

    if (auto* p = apvts.getParameter("uni_voices")) p->setValueNotifyingHost(p->convertTo0to1(static_cast<float>(uv - 1)));
    if (auto* p = apvts.getParameter("uni_detune")) p->setValueNotifyingHost(p->convertTo0to1(udet));
    if (auto* p = apvts.getParameter("uni_spread")) p->setValueNotifyingHost(p->convertTo0to1(uspr));
    if (auto* p = apvts.getParameter("uni_free"))   p->setValueNotifyingHost(ufree ? 1.0f : 0.0f);

    {
        const juce::ScopedLock sl(engineLock);
        s2_set_eco(eng.ctx, eco);
        s2_seq_select_slot(eng.ctx, pslot);
        s2_unpack_io_rec(eng.ctx, rec, 1);
        if (slot >= 0 && slot < S2_NPROG)
        {
            /* restore active slot index without overwriting live patch */
            uint8_t liveRec[S2_IO_REC];
            s2_pack_io_rec(eng.ctx, liveRec, S2_LIVE_SLOT);
            liveRec[0] = static_cast<uint8_t>(slot);
            liveRec[1] = 1u;
            s2_unpack_io_rec(eng.ctx, liveRec, 1);
        }
        if (!patBuf.empty())
            s2_seq_set_bytes(eng.ctx, patBuf.data(), patSz);
        ensureUnisonCount(uv);
        if (activeUnisonCount > 1) syncAllUnisonCopies();
        applyUnisonTuningAndDesync(udet, ufree != 0);
    }
    syncParamsFromEngine();
}

/* ---- FXP / FXB / .s1seq / .mid File I/O ---- */
bool S2VaveAudioProcessor::saveFxpToFile(const juce::File& file)
{
    std::vector<uint8_t> buf(60 + S2_IO_REC, 0);
    std::memcpy(buf.data(), "CcnK", 4);
    writeBE32(buf.data() + 4, 52 + S2_IO_REC);
    std::memcpy(buf.data() + 8, "FPCh", 4);
    writeBE32(buf.data() + 12, 0x00010000);
    std::memcpy(buf.data() + 16, "S1Vv", 4);
    writeBE32(buf.data() + 20, 0x00010000);
    writeBE32(buf.data() + 24, 87);
    char nm[10]{};
    {
        const juce::ScopedLock sl(engineLock);
        s2_get_live_name(eng.ctx, nm);
        s2_pack_io_rec(eng.ctx, buf.data() + 60, S2_LIVE_SLOT);
    }
    std::memcpy(buf.data() + 28, nm, juce::jmin(static_cast<size_t>(9), std::strlen(nm)));
    writeBE32(buf.data() + 56, S2_IO_REC);
    return file.replaceWithData(buf.data(), buf.size());
}

bool S2VaveAudioProcessor::saveFxbToFile(const juce::File& file)
{
    std::vector<uint8_t> buf(160 + S2_NPROG * S2_IO_REC, 0);
    std::memcpy(buf.data(), "CcnK", 4);
    writeBE32(buf.data() + 4, 152 + S2_NPROG * S2_IO_REC);
    std::memcpy(buf.data() + 8, "FBCh", 4);
    writeBE32(buf.data() + 12, 0x00010000);
    std::memcpy(buf.data() + 16, "S1Vv", 4);
    writeBE32(buf.data() + 20, 0x00010000);
    writeBE32(buf.data() + 24, S2_NPROG);
    writeBE32(buf.data() + 156, S2_NPROG * S2_IO_REC);
    {
        const juce::ScopedLock sl(engineLock);
        for (int n = 0; n < S2_NPROG; ++n)
            s2_pack_io_rec(eng.ctx, buf.data() + 160 + n * S2_IO_REC, n);
    }
    return file.replaceWithData(buf.data(), buf.size());
}

juce::String S2VaveAudioProcessor::loadFxpOrFxbFile(const juce::File& file)
{
    juce::MemoryBlock mb;
    if (!file.loadFileAsData(mb) || mb.getSize() < 60)
        return "BAD FILE";
    const auto* d = static_cast<const uint8_t*>(mb.getData());
    if (std::memcmp(d, "SVS1", 4) == 0)
        return applyPatternBytes(d, static_cast<int>(mb.getSize())) ? "LOADED SEQ" : "BAD SEQ";
    if (std::memcmp(d, "CcnK", 4) != 0)
        return "NOT FXP/FXB";

    if (std::memcmp(d + 8, "FPCh", 4) == 0 && mb.getSize() >= 60 + S2_IO_REC)
    {
        applyIoRec(d + 60, true);
        return "LOADED FXP";
    }
    if (std::memcmp(d + 8, "FBCh", 4) == 0)
    {
        uint32_t n = readBE32(d + 24);
        {
            const juce::ScopedLock sl(engineLock);
            for (uint32_t k = 0; k < n && k < S2_NPROG && 160 + (k + 1) * S2_IO_REC <= mb.getSize(); ++k)
                s2_unpack_io_rec(eng.ctx, d + 160 + k * S2_IO_REC, 0);
            s2_load_prog(eng.ctx, s2_get_prog(eng.ctx));
        }
        syncParamsFromEngine();
        return "LOADED FXB";
    }
    return "UNKNOWN CHUNK";
}

bool S2VaveAudioProcessor::saveSeqToFile(const juce::File& file)
{
    int sz = s2_seq_sizeof();
    std::vector<uint8_t> buf(static_cast<size_t>(sz));
    if (!copyPatternBytes(buf.data(), sz)) return false;
    return file.replaceWithData(buf.data(), buf.size());
}

bool S2VaveAudioProcessor::loadSeqFromFile(const juce::File& file)
{
    juce::MemoryBlock mb;
    if (!file.loadFileAsData(mb)) return false;
    return applyPatternBytes(static_cast<const uint8_t*>(mb.getData()), static_cast<int>(mb.getSize()));
}

bool S2VaveAudioProcessor::exportMidiToFile(const juce::File& file)
{
    constexpr int PPQ = 480;
    constexpr int divPerQ[6] = {1, 2, 4, 8, 3, 6};
    juce::MidiFile mf;
    mf.setTicksPerQuarterNote(PPQ);

    float bpm = 120.0f;
    {
        const juce::ScopedLock sl(engineLock);
        bpm = s2_get_tempo(eng.ctx);
    }
    juce::MidiMessageSequence metaSeq;
    metaSeq.addEvent(juce::MidiMessage::tempoMetaEvent(static_cast<int>(60000000.0 / juce::jlimit(40.0f, 240.0f, bpm))), 0.0);
    mf.addTrack(metaSeq);

    for (int t = 0; t < 2; ++t)
    {
        auto trk = getSeqTrack(t);
        if (trk.len <= 0) continue;
        juce::MidiMessageSequence seq;
        double stepTicks = static_cast<double>(PPQ) / divPerQ[juce::jlimit(0, 5, trk.div)];
        for (int s = 0; s < trk.len; ++s)
        {
            auto st = getSeqStep(t, s);
            if (st.ratch & 0x80) continue;
            double swingOff = (s % 2 == 1) ? ((trk.swing - 50) / 50.0) * stepTicks * 0.5 : 0.0;
            double onTick = s * stepTicks + swingOff;
            double dur = (st.gate >= 127) ? stepTicks : (st.gate / 127.0) * stepTicks;
            for (int c = 0; c < S2_SEQ_CHORD; ++c)
            {
                if (!st.note[c]) continue;
                int note = juce::jlimit(1, 127, static_cast<int>(st.note[c]) + trk.transp);
                seq.addEvent(juce::MidiMessage::noteOn(t + 1, note, static_cast<juce::uint8>(juce::jlimit(1, 127, static_cast<int>(st.vel)))), onTick);
                seq.addEvent(juce::MidiMessage::noteOff(t + 1, note), onTick + dur);
            }
        }
        seq.updateMatchedPairs();
        mf.addTrack(seq);
    }

    juce::FileOutputStream fos(file);
    if (!fos.openedOk()) return false;
    fos.setPosition(0);
    fos.truncate();
    return mf.writeTo(fos);
}

juce::AudioProcessorEditor* S2VaveAudioProcessor::createEditor()
{
    return new S2VaveAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new S2VaveAudioProcessor();
}
