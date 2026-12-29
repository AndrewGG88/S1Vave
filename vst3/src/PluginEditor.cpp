/* SPDX-License-Identifier: GPL-3.0-only */
#include "PluginEditor.h"

void S2VaveAudioProcessorEditor::RackContent::paint(juce::Graphics& g)
{
    g.fillAll(S2Col::bg);
    for (const auto& p : panels)
    {
        auto rf = p.r.toFloat();
        /* Bottom drop shadow matching VIBE FM .panel */
        g.setColour(juce::Colours::black.withAlpha(0.38f));
        g.fillRoundedRectangle(rf.translated(0.0f, 2.5f), 7.0f);

        juce::ColourGradient grad(S2Col::panelTop, rf.getX(), rf.getY(),
                                  S2Col::panelBot, rf.getX(), rf.getBottom(), false);
        g.setGradientFill(grad);
        g.fillRoundedRectangle(rf, 7.0f);

        g.setColour(S2Col::panelBorder);
        g.drawRoundedRectangle(rf, 7.0f, 1.0f);

        /* Faint top inner bevel highlight */
        g.setColour(juce::Colours::white.withAlpha(0.05f));
        g.drawHorizontalLine(p.r.getY() + 1, rf.getX() + 7.0f, rf.getRight() - 7.0f);

        /* Header bottom divider matching VIBE FM .panel-header */
        g.setColour(juce::Colours::white.withAlpha(0.06f));
        g.drawHorizontalLine(p.r.getY() + 27, rf.getX() + 8.0f, rf.getRight() - 8.0f);

        g.setColour(p.col);
        g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
        g.drawText(p.title, p.r.getX() + 10, p.r.getY() + 6, p.r.getWidth() - 20, 18, juce::Justification::centredLeft);
    }
}

S2VaveAudioProcessorEditor::KnobItem& S2VaveAudioProcessorEditor::addKnob(const char* paramId, const char* title, juce::Colour accent)
{
    auto item = std::make_unique<KnobItem>();
    item->slider = std::make_unique<KnobSlider>();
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

    badgeLbl.setText("VIRTUAL ANALOG", juce::dontSendNotification);
    badgeLbl.setFont(juce::FontOptions(8.5f, juce::Font::bold));
    badgeLbl.setColour(juce::Label::backgroundColourId, S2Col::teal);
    badgeLbl.setColour(juce::Label::textColourId, juce::Colour(0xff111111));
    badgeLbl.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(badgeLbl);

    segDisplay.setFont(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(), 15.5f, juce::Font::bold));
    segDisplay.setColour(juce::Label::backgroundColourId, S2Col::segBg);
    segDisplay.setColour(juce::Label::textColourId, S2Col::segRed);
    segDisplay.setColour(juce::Label::outlineColourId, S2Col::segBorder);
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

    /* Main Rack (Zero-Scroll with 3-Tab Lower Deck) */
    addAndMakeVisible(rack);

    auto setupTab = [this](juce::TextButton& b, int idx) {
        b.setClickingTogglesState(true);
        b.setRadioGroupId(9001);
        b.setColour(juce::TextButton::buttonOnColourId, S2Col::teal);
        b.setColour(juce::TextButton::textColourOnId, juce::Colour(0xff111111));
        b.onClick = [this, idx] { setLowerTab(idx); };
        rack.addAndMakeVisible(b);
    };
    setupTab(tabVoiceBtn, TabVoiceSync);
    setupTab(tabDrawBtn, TabDrawChop);
    setupTab(tabSeqBtn, TabSequencer);
    tabVoiceBtn.setToggleState(true, juce::dontSendNotification);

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

    /* Panel 6B: VOICE, PORTAMENTO & CHORD MEMORY */
    cPolyMode  = &addChoice("poly_mode", "VOICING");
    cPortaMode = &addChoice("porta_mode", "PORTA MODE");
    kPortaTime = &addKnob("porta_time", "PORTA", S2Col::teal);
    tChordSw2  = &addToggle("chord_sw2", "V2");
    kChordKs2  = &addKnob("chord_ks2", "V2 SEMI", S2Col::blue);
    tChordSw3  = &addToggle("chord_sw3", "V3");
    kChordKs3  = &addKnob("chord_ks3", "V3 SEMI", S2Col::blue);
    tChordSw4  = &addToggle("chord_sw4", "V4");
    kChordKs4  = &addKnob("chord_ks4", "V4 SEMI", S2Col::blue);

    for (auto* t : {tChordSw2, tChordSw3, tChordSw4})
    {
        t->btn->setColour(juce::TextButton::buttonOnColourId, S2Col::teal);
        t->btn->setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    }

    auto setParamRaw = [this](const char* id, float v) {
        if (auto* prm = proc.apvts.getParameter(id))
            prm->setValueNotifyingHost(prm->convertTo0to1(v));
    };
    auto applyChordPreset = [this, setParamRaw](bool s2, float k2, bool s3, float k3, bool s4, float k4) {
        setParamRaw("poly_mode", 3.0f);
        setParamRaw("chord_sw2", s2 ? 1.0f : 0.0f);
        setParamRaw("chord_ks2", k2);
        setParamRaw("chord_sw3", s3 ? 1.0f : 0.0f);
        setParamRaw("chord_ks3", k3);
        setParamRaw("chord_sw4", s4 ? 1.0f : 0.0f);
        setParamRaw("chord_ks4", k4);
        refreshChordControls();
    };
    auto wireChord = [this, applyChordPreset](juce::TextButton& b, bool s2, float k2, bool s3, float k3, bool s4, float k4) {
        b.onClick = [applyChordPreset, s2, k2, s3, k3, s4, k4] { applyChordPreset(s2, k2, s3, k3, s4, k4); };
        rack.addAndMakeVisible(b);
    };
    wireChord(chMajBtn,  true,  4.0f, true,  7.0f,  true, 12.0f);
    wireChord(chMinBtn,  true,  3.0f, true,  7.0f,  true, 12.0f);
    wireChord(chMaj7Btn, true,  4.0f, true,  7.0f,  true, 11.0f);
    wireChord(chMin7Btn, true,  3.0f, true,  7.0f,  true, 10.0f);
    wireChord(ch5thBtn,  true,  7.0f, true, 12.0f, false,  0.0f);
    wireChord(chOctBtn,  true, 12.0f, true,-12.0f, false,  0.0f);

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
    setResizeLimits(940, 720, 1600, 1080);
    setSize(1180, 780);

    refreshHeader();
    setLowerTab(TabVoiceSync);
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

    /* Floating rounded header card matching VIBE FM header */
    auto hdr = juce::Rectangle<float>(8.0f, 6.0f, static_cast<float>(getWidth() - 16), 68.0f);
    g.setColour(juce::Colours::black.withAlpha(0.35f));
    g.fillRoundedRectangle(hdr.translated(0.0f, 2.0f), 6.0f);
    g.setColour(S2Col::headerBg);
    g.fillRoundedRectangle(hdr, 6.0f);
    g.setColour(S2Col::panelBorder);
    g.drawRoundedRectangle(hdr, 6.0f, 1.0f);

    /* Subtle divider between header Row 1 and Row 2 */
    g.setColour(juce::Colours::white.withAlpha(0.06f));
    g.drawHorizontalLine(40, hdr.getX() + 10.0f, hdr.getRight() - 10.0f);

    /* Subtle dim V3.0 tag right next to VIRTUAL ANALOG badge */
    g.setColour(S2Col::textDim);
    g.setFont(juce::FontOptions(9.0f, juce::Font::bold));
    g.drawText("V3.0", 242, 11, 34, 22, juce::Justification::centredLeft);

    /* Unison pill backdrop in Header Row 1 (dynamically widened) */
    const int uniX = 276;
    const int uniW = juce::jmax(396, getWidth() - 256 - uniX);
    g.setColour(juce::Colours::black.withAlpha(0.32f));
    g.fillRoundedRectangle(static_cast<float>(uniX), 9.0f, static_cast<float>(uniW), 26.0f, 4.0f);
    g.setColour(juce::Colours::white.withAlpha(0.08f));
    g.drawRoundedRectangle(static_cast<float>(uniX), 9.0f, static_cast<float>(uniW), 26.0f, 4.0f, 1.0f);

    /* Transpose pill backdrop in Header Row 1 */
    auto tp = juce::Rectangle<float>(static_cast<float>(getWidth() - 246), 9.0f, 102.0f, 26.0f);
    g.setColour(juce::Colours::black.withAlpha(0.35f));
    g.fillRoundedRectangle(tp, 4.0f);
    g.setColour(juce::Colours::white.withAlpha(0.08f));
    g.drawRoundedRectangle(tp, 4.0f, 1.0f);

    if (logoDrawable)
        logoDrawable->drawWithin(g, juce::Rectangle<float>(18.0f, 10.0f, 118.0f, 24.0f),
                                 juce::RectanglePlacement::xLeft | juce::RectanglePlacement::yMid, 1.0f);
}

void S2VaveAudioProcessorEditor::resized()
{
    int w = getWidth();
    int h = getHeight();

    /* Header row 1 inside floating rounded card */
    brandLbl.setBounds(18, 9, 118, 26);
    badgeLbl.setBounds(142, 13, 94, 18);

    const int uniX = 276;
    const int uniW = juce::jmax(396, w - 256 - uniX);
    const int fixedW = 6 + 48 + 4 + 62 + 6 + 28 + 2 + 6 + 28 + 2 + 6 + 56 + 4;
    const int sliderArea = juce::jmax(100, uniW - fixedW);
    const int detW = sliderArea / 2;
    const int sprW = sliderArea - detW;
    int ux = uniX + 6;
    uniTitleLbl.setBounds(ux, 11, 48, 22);  ux += 48 + 4;
    uniVoicesBox.setBounds(ux, 11, 62, 22); ux += 62 + 6;
    uniDetLbl.setBounds(ux, 11, 28, 22);    ux += 28 + 2;
    uniDetSlider.setBounds(ux, 11, detW, 22); ux += detW + 6;
    uniSprLbl.setBounds(ux, 11, 28, 22);    ux += 28 + 2;
    uniSprSlider.setBounds(ux, 11, sprW, 22); ux += sprW + 6;
    uniFreeBtn.setBounds(uniX + uniW - 60, 11, 56, 22);

    transpDn.setBounds(w - 242, 11, 22, 22);
    transpLbl.setBounds(w - 218, 11, 46, 22);
    transpUp.setBounds(w - 170, 11, 22, 22);
    playBtn.setBounds(w - 134, 11, 60, 22);
    volLbl.setBounds(w - 64, 7, 46, 11);
    volSlider.setBounds(w - 57, 17, 32, 21);

    /* Header row 2 */
    segDisplay.setBounds(18, 45, 220, 24);
    prevBtn.setBounds(250, 45, 26, 24);
    presetBox.setBounds(280, 45, 204, 24);
    nextBtn.setBounds(488, 45, 26, 24);
    initBtn.setBounds(524, 45, 48, 24);
    renameBtn.setBounds(576, 45, 62, 24);
    saveBtn.setBounds(642, 45, 52, 24);

    /* Footer keyboard */
    int kbH = 98;
    keyboardBar.setBounds(0, h - kbH, w, kbH);

    /* Main rack (zero-scroll) */
    int rackH = juce::jmax(520, h - 78 - kbH);
    rack.setBounds(0, 78, w, rackH);
    layoutRack(w, rackH);
}

void S2VaveAudioProcessorEditor::setLowerTab(int tab)
{
    activeLowerTab = juce::jlimit(0, 2, tab);
    tabVoiceBtn.setToggleState(activeLowerTab == TabVoiceSync, juce::dontSendNotification);
    tabDrawBtn.setToggleState(activeLowerTab == TabDrawChop, juce::dontSendNotification);
    tabSeqBtn.setToggleState(activeLowerTab == TabSequencer, juce::dontSendNotification);

    const bool showVoice = (activeLowerTab == TabVoiceSync);
    const bool showDraw  = (activeLowerTab == TabDrawChop);
    const bool showSeq   = (activeLowerTab == TabSequencer);

    auto setChoiceVis = [](ChoiceItem* c, bool v) {
        if (!c) return;
        c->box->setVisible(v);
        if (c->label) c->label->setVisible(v);
    };
    auto setKnobVis = [](KnobItem* k, bool v) {
        if (!k) return;
        k->slider->setVisible(v);
        k->label->setVisible(v);
    };

    /* Tab 0: Voice, Chord & Sync */
    setChoiceVis(cPolyMode, showVoice);
    setChoiceVis(cPortaMode, showVoice);
    setKnobVis(kPortaTime, showVoice);
    for (auto* t : {tChordSw2, tChordSw3, tChordSw4}) if (t) t->btn->setVisible(showVoice);
    for (auto* k : {kChordKs2, kChordKs3, kChordKs4}) setKnobVis(k, showVoice);
    for (auto* b : {&chMajBtn, &chMinBtn, &chMaj7Btn, &chMin7Btn, &ch5thBtn, &chOctBtn}) b->setVisible(showVoice);
    for (auto* b : {&fxpSaveBtn, &fxbSaveBtn, &fxLoadBtn, &fm1GrabBtn, &fm1SendBtn, &fm1GrabAllBtn, &fm1SendAllBtn,
                    &seqGrabBtn, &seqSendBtn, &seqSaveBtn, &seqLoadBtn, &midExpBtn})
        b->setVisible(showVoice);

    /* Tab 1: OSC Draw & Chop */
    setChoiceVis(cDrawSw, showDraw);
    setKnobVis(kDrawMult, showDraw);
    drawComp.setVisible(showDraw);
    for (auto* b : {&drawSaw, &drawSqr, &drawTri, &drawRnd, &drawClr}) b->setVisible(showDraw);
    chopTgtBox.setVisible(showDraw);
    setKnobVis(kChopOvtn, showDraw);
    setKnobVis(kChopComb, showDraw);
    chopComp.setVisible(showDraw);
    for (auto* b : {&chopAll, &chopAlt, &chopOdd, &chopQtr, &chopClr}) b->setVisible(showDraw);

    /* Tab 2: 64-Step Sequencer */
    seqPanel.setVisible(showSeq);

    if (rack.getWidth() > 0 && rack.getHeight() > 0)
        layoutRack(rack.getWidth(), rack.getHeight());
    rack.repaint();
}

void S2VaveAudioProcessorEditor::layoutRack(int rackW, int rackH)
{
    rack.panels.clear();
    const int pad = 8;
    const int gap = 6;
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
    int r1y = 4, r1h = 172;
    rack.panels.push_back({{x0, r1y, col3, r1h}, "OSC 1 & SUB", S2Col::teal});
    rack.panels.push_back({{x1, r1y, col3, r1h}, "OSC 2 & MOD", S2Col::blue});
    rack.panels.push_back({{x2, r1y, col3, r1h}, "FILTER", S2Col::orange});

    {
        int kw = (col3 - 16) / 4;
        placeChoice(cRange, x0 + col3 - 78, r1y + 4, 70, 19);
        placeKnob(kSaw, x0 + 8, r1y + 31, kw, 62);
        placeKnob(kPulse, x0 + 8 + kw, r1y + 31, kw, 62);
        placeKnob(kPwm, x0 + 8 + kw * 2, r1y + 31, kw, 62);
        placeChoice(cPwmSrc, x0 + 10 + kw * 3, r1y + 40, kw - 4, 22);
        placeKnob(kSub, x0 + 8, r1y + 99, kw, 62);
        placeChoice(cSubType, x0 + 10 + kw, r1y + 108, kw - 4, 22);
        placeKnob(kNoise, x0 + 8 + kw * 2, r1y + 99, kw, 62);
        placeChoice(cNoiseMode, x0 + 10 + kw * 3, r1y + 96, kw - 4, 19);
        placeKnob(kFine, x0 + 8 + kw * 3, r1y + 127, kw, 42);
    }
    {
        int kw = (col3 - 16) / 4;
        tSync->btn->setBounds(x1 + col3 - 146, r1y + 4, 54, 19);
        placeChoice(cOsc2Wave, x1 + col3 - 86, r1y + 4, 78, 19);
        placeKnob(kOsc2Lvl, x1 + 8, r1y + 31, kw, 62);
        placeKnob(kOsc2Shape, x1 + 8 + kw, r1y + 31, kw, 62);
        placeKnob(kOsc2Semi, x1 + 8 + kw * 2, r1y + 31, kw, 62);
        placeKnob(kOsc2Det, x1 + 8 + kw * 3, r1y + 31, kw, 62);
        placeKnob(kFm, x1 + 8, r1y + 99, kw, 62);
        placeKnob(kRing, x1 + 8 + kw, r1y + 99, kw, 62);
        placeKnob(kSpread, x1 + 8 + kw * 2, r1y + 99, kw, 62);
        placeKnob(kDetune, x1 + 8 + kw * 3, r1y + 99, kw, 62);
    }
    {
        int kw = (col3 - 16) / 5;
        placeChoice(cFltColor, x2 + col3 - 82, r1y + 4, 74, 19);
        placeKnob(kCut, x2 + 8, r1y + 31, kw, 62);
        placeKnob(kReso, x2 + 8 + kw, r1y + 31, kw, 62);
        placeKnob(kFenv, x2 + 8 + kw * 2, r1y + 31, kw, 62);
        placeKnob(kKeyTrk, x2 + 8 + kw * 3, r1y + 31, kw, 62);
        placeKnob(kFltBend, x2 + 8 + kw * 4, r1y + 31, kw, 62);
        fltCurve.setBounds(x2 + 10, r1y + 100, col3 - 20, 64);
    }

    /* Row 2: ENV, LFO 1&2, FX */
    int r2y = r1y + r1h + gap, r2h = 244;
    rack.panels.push_back({{x0, r2y, col3, r2h}, "ENVELOPE (ADSR)", S2Col::teal});
    rack.panels.push_back({{x1, r2y, col3, r2h}, "LFO 1 & 2 (MOD)", S2Col::blue});
    rack.panels.push_back({{x2, r2y, col3, r2h}, "EFFECTS & PHASER", S2Col::orange});

    {
        int kw = (col3 - 16) / 4;
        placeChoice(cAmpMode, x0 + col3 - 134, r2y + 4, 58, 19);
        placeChoice(cEnvTrg, x0 + col3 - 72, r2y + 4, 64, 19);
        placeKnob(kAtt, x0 + 8, r2y + 31, kw, 66);
        placeKnob(kDec, x0 + 8 + kw, r2y + 31, kw, 66);
        placeKnob(kSus, x0 + 8 + kw * 2, r2y + 31, kw, 66);
        placeKnob(kRel, x0 + 8 + kw * 3, r2y + 31, kw, 66);
        envCurve.setBounds(x0 + 10, r2y + 106, col3 - 20, 130);
    }
    {
        int kw = (col3 - 16) / 5;
        placeChoice(cLfoWave, x1 + col3 - 78, r2y + 4, 70, 19);
        placeKnob(kLfoRate, x1 + 8, r2y + 30, kw, 60);
        placeKnob(kLfoPitch, x1 + 8 + kw, r2y + 30, kw, 60);
        placeKnob(kLfoFlt, x1 + 8 + kw * 2, r2y + 30, kw, 60);
        placeKnob(kLfoMod, x1 + 8 + kw * 3, r2y + 30, kw, 60);
        placeKnob(kOscBend, x1 + 8 + kw * 4, r2y + 30, kw, 60);

        int bw = (col3 - 24) / 3;
        tLfoSync->btn->setBounds(x1 + 8, r2y + 93, bw, 19);
        tLfoTrig->btn->setBounds(x1 + 12 + bw, r2y + 93, bw, 19);
        tLfoFast->btn->setBounds(x1 + 16 + bw * 2, r2y + 93, bw, 19);

        placeChoice(cMod2Wave, x1 + 8, r2y + 122, kw, 20);
        placeKnob(kMod2Rate, x1 + 8 + kw, r2y + 117, kw, 58);
        placeChoice(cMod2Tgt, x1 + 8 + kw * 2, r2y + 122, kw + 8, 20);
        placeKnob(kMod2Amt, x1 + 16 + kw * 3, r2y + 117, kw - 4, 58);
        placeChoice(cMod2Pol, x1 + 12 + kw * 4, r2y + 122, kw - 4, 20);
        lfoCurve.setBounds(x1 + 10, r2y + 180, col3 - 20, 56);
    }
    {
        int kw = (col3 - 16) / 5;
        ecoBtn.setBounds(x2 + col3 - 150, r2y + 4, 72, 19);
        placeChoice(cChoMode, x2 + col3 - 74, r2y + 4, 66, 19);
        placeKnob(kDlyTime, x2 + 8, r2y + 28, kw, 54);
        placeKnob(kDlyLvl, x2 + 8 + kw, r2y + 28, kw, 54);
        placeKnob(kDlyFb, x2 + 8 + kw * 2, r2y + 28, kw, 54);
        placeChoice(cDlySync, x2 + 10 + kw * 3, r2y + 40, kw - 2, 19);
        placeKnob(kRevTime, x2 + 8 + kw * 4, r2y + 28, kw, 54);

        placeKnob(kRevLvl, x2 + 8, r2y + 84, kw, 52);
        placeKnob(kRevPre, x2 + 8 + kw, r2y + 84, kw, 52);
        placeChoice(cRevType, x2 + 10 + kw * 2, r2y + 92, kw + 2, 19);
        placeChoice(cFxMode, x2 + 12 + kw * 3 + 2, r2y + 92, kw - 4, 19);
        placeKnob(kFxAmt, x2 + 8 + kw * 4, r2y + 84, kw, 52);

        placeKnob(kFxMix, x2 + 8, r2y + 138, kw, 50);
        placeChoice(cPhrType, x2 + 10 + kw, r2y + 146, kw + 4, 19);
        placeChoice(cPhrStage, x2 + 14 + kw * 2 + 4, r2y + 146, kw - 6, 19);
        placeKnob(kPhrMix, x2 + 8 + kw * 3 + 4, r2y + 138, kw - 2, 50);
        placeKnob(kPhrRate, x2 + 8 + kw * 4 + 2, r2y + 138, kw - 2, 50);

        int pw = (col3 - 16) / 4;
        placeKnob(kPhrMod, x2 + 8, r2y + 190, pw, 50);
        placeKnob(kPhrFb, x2 + 8 + pw, r2y + 190, pw, 50);
        placeKnob(kPhrFreq, x2 + 8 + pw * 2, r2y + 190, pw, 50);
        placeKnob(kPhrSpread, x2 + 8 + pw * 3, r2y + 190, pw, 50);
    }

    /* Tab Bar Strip */
    int tabY = r2y + r2h + gap, tabH = 24;
    tabVoiceBtn.setBounds(pad, tabY, 176, tabH);
    tabDrawBtn.setBounds(pad + 182, tabY, 146, tabH);
    tabSeqBtn.setBounds(pad + 334, tabY, 146, tabH);
    ioStatusLbl.setBounds(pad + 488, tabY, juce::jmax(100, rackW - pad - (pad + 488)), tabH);

    /* Lower Deck (switches cleanly between 3 tabs, zero scrolling) */
    int deckY = tabY + tabH + 4;
    int deckH = juce::jmax(138, rackH - deckY - 6);

    if (activeLowerTab == TabVoiceSync)
    {
        int vcH = 82;
        rack.panels.push_back({{pad, deckY, rackW - pad * 2, vcH}, "VOICE & CHORD", S2Col::blue});
        int vy = deckY + 26;
        placeChoice(cPolyMode,  pad + 10,  vy + 8, 84, 21);
        placeChoice(cPortaMode, pad + 100, vy + 8, 84, 21);
        placeKnob(kPortaTime,   pad + 190, vy,     64, 54);

        int cx = pad + 268;
        auto placeChordVoice = [&](ToggleItem* t, KnobItem* k) {
            t->btn->setBounds(cx, vy + 18, 40, 21);
            placeKnob(k, cx + 44, vy, 64, 54);
            cx += 112;
        };
        placeChordVoice(tChordSw2, kChordKs2);
        placeChordVoice(tChordSw3, kChordKs3);
        placeChordVoice(tChordSw4, kChordKs4);

        const int bw = 36, bg = 4;
        int px = rackW - pad - 10 - (bw * 6 + bg * 5);
        for (auto* b : {&chMajBtn, &chMinBtn, &chMaj7Btn, &chMin7Btn, &ch5thBtn, &chOctBtn})
        {
            b->setBounds(px, vy + 18, bw, 21);
            px += bw + bg;
        }

        int syncY = deckY + vcH + 4;
        int syncH = juce::jmax(50, deckH - vcH - 4);
        rack.panels.push_back({{pad, syncY, rackW - pad * 2, syncH}, "PATCH, SEQUENCE & FM-1 SYNC", S2Col::teal});
        int by = syncY + 27, bh = 22;
        int innerW = rackW - pad * 2 - 20;
        const int totalBtns = 12;
        const int bGap = 4;
        int uniBw = (innerW - bGap * (totalBtns - 1)) / totalBtns;
        int bx = pad + 10;
        for (auto* b : {&fxpSaveBtn, &fxbSaveBtn, &fxLoadBtn, &fm1GrabBtn, &fm1SendBtn, &fm1GrabAllBtn, &fm1SendAllBtn,
                        &seqGrabBtn, &seqSendBtn, &seqSaveBtn, &seqLoadBtn, &midExpBtn})
        {
            b->setBounds(bx, by, uniBw, bh);
            bx += uniBw + bGap;
        }
    }
    else if (activeLowerTab == TabDrawChop)
    {
        int col2 = (rackW - pad * 2 - gap) / 2;
        rack.panels.push_back({{x0, deckY, col2, deckH}, "OSC DRAW (16-STEP WAVE)", S2Col::teal});
        rack.panels.push_back({{x0 + col2 + gap, deckY, col2, deckH}, "OSC CHOP (HARMONIC MASK)", S2Col::orange});
        {
            placeChoice(cDrawSw, x0 + 180, deckY + 4, 74, 19);
            placeKnob(kDrawMult, x0 + 10, deckY + 30, 56, 46);
            drawSaw.setBounds(x0 + col2 - 208, deckY + 4, 38, 19);
            drawSqr.setBounds(x0 + col2 - 167, deckY + 4, 38, 19);
            drawTri.setBounds(x0 + col2 - 126, deckY + 4, 38, 19);
            drawRnd.setBounds(x0 + col2 - 85, deckY + 4, 38, 19);
            drawClr.setBounds(x0 + col2 - 44, deckY + 4, 38, 19);
            drawComp.setBounds(x0 + 8, deckY + 80, col2 - 16, juce::jmax(48, deckH - 88));
        }
        {
            int cx = x0 + col2 + gap;
            chopTgtBox.setBounds(cx + 190, deckY + 4, 68, 19);
            placeKnob(kChopOvtn, cx + 10, deckY + 30, 56, 46);
            placeKnob(kChopComb, cx + 72, deckY + 30, 56, 46);
            chopAll.setBounds(cx + col2 - 208, deckY + 4, 38, 19);
            chopAlt.setBounds(cx + col2 - 167, deckY + 4, 38, 19);
            chopOdd.setBounds(cx + col2 - 126, deckY + 4, 38, 19);
            chopQtr.setBounds(cx + col2 - 85, deckY + 4, 38, 19);
            chopClr.setBounds(cx + col2 - 44, deckY + 4, 38, 19);
            chopComp.setBounds(cx + 8, deckY + 80, col2 - 16, juce::jmax(48, deckH - 88));
        }
    }
    else
    {
        seqPanel.setBounds(pad, deckY, rackW - pad * 2, deckH);
    }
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
    refreshChordControls();
}

void S2VaveAudioProcessorEditor::refreshChordControls()
{
    bool isChord = (cPolyMode && cPolyMode->box->getSelectedId() == 4);
    float grpAlpha = isChord ? 1.0f : 0.55f;
    auto setVoiceAlpha = [grpAlpha](ToggleItem* t, KnobItem* k) {
        if (!t || !k) return;
        bool on = t->btn->getToggleState();
        t->btn->setAlpha(grpAlpha);
        float ka = grpAlpha * (on ? 1.0f : 0.45f);
        k->label->setAlpha(ka);
        k->slider->setAlpha(ka);
    };
    setVoiceAlpha(tChordSw2, kChordKs2);
    setVoiceAlpha(tChordSw3, kChordKs3);
    setVoiceAlpha(tChordSw4, kChordKs4);

    if (cPortaMode && kPortaTime)
    {
        float pa = (cPortaMode->box->getSelectedId() == 1) ? 0.45f : 1.0f;
        kPortaTime->label->setAlpha(pa);
        kPortaTime->slider->setAlpha(pa);
    }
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
    refreshChordControls();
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
