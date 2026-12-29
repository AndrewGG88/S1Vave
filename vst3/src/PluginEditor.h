/* SPDX-License-Identifier: GPL-3.0-only */
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include "S2LookAndFeel.h"
#include "CurveDisplays.h"
#include "SequencerPanel.h"
#include "KeyboardBar.h"

class S2VaveAudioProcessorEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit S2VaveAudioProcessorEditor(S2VaveAudioProcessor&);
    ~S2VaveAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    class KnobSlider final : public juce::Slider
    {
    public:
        void mouseWheelMove(const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel) override
        {
            if (isRotary())
            {
                const float tbH = static_cast<float>(getTextBoxHeight());
                const float rotaryH = juce::jmax(1.0f, static_cast<float>(getHeight()) - tbH);
                const float cx = static_cast<float>(getWidth()) * 0.5f;
                const float cy = rotaryH * 0.5f;
                const float radius = juce::jmin(static_cast<float>(getWidth()), rotaryH) * 0.5f;
                if (e.position.getDistanceFrom({cx, cy}) > radius)
                    return;
            }
            juce::Slider::mouseWheelMove(e, wheel);
        }
    };

    enum LowerTab { TabVoiceSync = 0, TabDrawChop = 1, TabSequencer = 2 };

    struct KnobItem {
        std::unique_ptr<juce::Slider> slider;
        std::unique_ptr<juce::Label> label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> att;
        juce::Rectangle<int> area;
    };
    struct ChoiceItem {
        std::unique_ptr<juce::ComboBox> box;
        std::unique_ptr<juce::Label> label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> att;
    };
    struct ToggleItem {
        std::unique_ptr<juce::TextButton> btn;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> att;
    };

    struct RackContent final : public juce::Component {
        void paint(juce::Graphics& g) override;
        struct PanelBox { juce::Rectangle<int> r; juce::String title; juce::Colour col; };
        std::vector<PanelBox> panels;
    };

    KnobItem& addKnob(const char* paramId, const char* title, juce::Colour accent);
    ChoiceItem& addChoice(const char* paramId, const char* title = nullptr);
    ToggleItem& addToggle(const char* paramId, const char* title);
    void refreshHeader();
    void setLowerTab(int tab);
    void layoutRack(int rackW, int rackH);
    void timerCallback() override;
    void chooseSaveFile(const juce::String& title, const juce::String& defaultName, const juce::String& pattern,
                        std::function<void(const juce::File&)> fn);
    void chooseOpenFile(const juce::String& title, const juce::String& pattern,
                        std::function<void(const juce::File&)> fn);

    S2VaveAudioProcessor& proc;
    S2LookAndFeel lnf;

    /* Fixed Header */
    std::unique_ptr<juce::Drawable> logoDrawable;
    juce::Label brandLbl, badgeLbl, segDisplay;
    juce::TextButton prevBtn{"<"}, nextBtn{">"}, initBtn{"INIT"}, renameBtn{"RENAME"}, saveBtn{"SAVE"};
    juce::TextButton playBtn{"PLAY"}, transpDn{"-"}, transpUp{"+"};
    juce::ComboBox presetBox;
    juce::Label transpLbl, volLbl;
    juce::Slider volSlider;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volAtt;

    /* Unison Multi-Engine Stack Strip (Header Row 1) */
    juce::Label uniTitleLbl, uniDetLbl, uniSprLbl;
    juce::ComboBox uniVoicesBox;
    juce::Slider uniDetSlider, uniSprSlider;
    juce::TextButton uniFreeBtn{"FREE"};
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> uniVoicesAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> uniDetAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> uniSprAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> uniFreeAtt;
    void refreshUnisonControls();

    /* Main Rack (Zero-Scroll with 3-Tab Lower Deck) */
    RackContent rack;
    int activeLowerTab = TabVoiceSync;
    juce::TextButton tabVoiceBtn{"VOICE & CHORD / SYNC"};
    juce::TextButton tabDrawBtn{"OSC DRAW & CHOP"};
    juce::TextButton tabSeqBtn{"64-STEP SEQUENCER"};

    std::vector<std::unique_ptr<KnobItem>> knobs;
    std::vector<std::unique_ptr<ChoiceItem>> choices;
    std::vector<std::unique_ptr<ToggleItem>> toggles;

    /* Specific parameter control pointers for clean panel layout */
    KnobItem *kSaw, *kPulse, *kPwm, *kSub, *kNoise, *kFine;
    ChoiceItem *cRange, *cPwmSrc, *cSubType, *cNoiseMode;

    KnobItem *kOsc2Lvl, *kOsc2Shape, *kOsc2Semi, *kOsc2Det, *kFm, *kRing, *kSpread, *kDetune;
    ChoiceItem *cOsc2Wave;
    ToggleItem *tSync;

    KnobItem *kCut, *kReso, *kFenv, *kKeyTrk, *kFltBend;
    ChoiceItem *cFltColor;
    CurveDisplayComponent fltCurve;

    KnobItem *kAtt, *kDec, *kSus, *kRel;
    ChoiceItem *cAmpMode, *cEnvTrg;
    CurveDisplayComponent envCurve;

    KnobItem *kLfoRate, *kLfoPitch, *kLfoFlt, *kLfoMod, *kOscBend;
    ChoiceItem *cLfoWave;
    ToggleItem *tLfoSync, *tLfoTrig, *tLfoFast;
    KnobItem *kMod2Rate, *kMod2Amt;
    ChoiceItem *cMod2Wave, *cMod2Tgt, *cMod2Pol;
    CurveDisplayComponent lfoCurve;

    KnobItem *kDlyTime, *kDlyLvl, *kDlyFb, *kRevTime, *kRevLvl, *kRevPre;
    KnobItem *kPhrMix, *kPhrRate, *kPhrMod, *kPhrFb, *kPhrFreq, *kPhrSpread, *kFxAmt, *kFxMix;
    ChoiceItem *cChoMode, *cDlySync, *cRevType, *cPhrType, *cPhrStage, *cFxMode;
    juce::TextButton ecoBtn{"HQ MODE"};

    /* Voice, Portamento & Chord Memory */
    ChoiceItem *cPolyMode, *cPortaMode;
    KnobItem *kPortaTime, *kChordKs2, *kChordKs3, *kChordKs4;
    ToggleItem *tChordSw2, *tChordSw3, *tChordSw4;
    juce::TextButton chMajBtn{"MAJ"}, chMinBtn{"MIN"}, chMaj7Btn{"M7"}, chMin7Btn{"m7"}, ch5thBtn{"5TH"}, chOctBtn{"OCT"};
    void refreshChordControls();

    KnobItem *kDrawMult, *kChopOvtn, *kChopComb;
    ChoiceItem *cDrawSw;
    OscDrawComponent drawComp;
    juce::TextButton drawSaw{"SAW"}, drawSqr{"SQR"}, drawTri{"TRI"}, drawRnd{"RND"}, drawClr{"CLR"};
    OscChopComponent chopComp;
    juce::ComboBox chopTgtBox;
    juce::TextButton chopAll{"ALL"}, chopAlt{"ALT"}, chopOdd{"ODD"}, chopQtr{"1/4"}, chopClr{"CLR"};

    SequencerPanel seqPanel;

    /* IO / Sync Bar */
    juce::TextButton fxpSaveBtn{"SAVE FXP"}, fxbSaveBtn{"SAVE FXB"}, fxLoadBtn{"LOAD FXP/B"};
    juce::TextButton fm1GrabBtn{"GRAB FM-1"}, fm1SendBtn{"SEND FM-1"}, fm1GrabAllBtn{"GRAB 128"}, fm1SendAllBtn{"SEND 128"};
    juce::TextButton seqGrabBtn{"GRAB SEQ"}, seqSendBtn{"SEND SEQ"}, seqSaveBtn{"SAVE .S1SEQ"}, seqLoadBtn{"LOAD .S1SEQ"}, midExpBtn{"EXPORT .MID"};
    juce::Label ioStatusLbl;

    /* Footer Keyboard */
    KeyboardBar keyboardBar;

    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(S2VaveAudioProcessorEditor)
};
