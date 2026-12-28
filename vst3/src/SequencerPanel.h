/* SPDX-License-Identifier: GPL-3.0-only */
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

class StepGridComponent final : public juce::Component
{
public:
    StepGridComponent(S2VaveAudioProcessor& p, std::function<void(int)> onSelect);
    void setTrack(int t) { trk = t ? 1 : 0; repaint(); }
    void setPage(int pg) { page = juce::jlimit(0, 15, pg); repaint(); }
    void setSelectedStep(int s) { sel = s; repaint(); }
    void paint(juce::Graphics& g) override;
    void mouseDown(const juce::MouseEvent& e) override;

private:
    S2VaveAudioProcessor& proc;
    std::function<void(int)> selectCb;
    int trk = 0, page = 0, sel = 0;
};

class SequencerPanel final : public juce::Component
{
public:
    explicit SequencerPanel(S2VaveAudioProcessor& p);
    void paint(juce::Graphics& g) override;
    void resized() override;
    void refreshFromEngine();

private:
    void loadTrackControls();
    void applyTrackControls();
    void loadStepControls();
    void applyStepControls();

    S2VaveAudioProcessor& proc;
    int activeTrk = 0;
    int activePage = 0;
    int selectedStep = 0;
    bool updatingUi = false;

    juce::ComboBox slotBox, divBox, noteBox;
    juce::TextButton trkABtn{"TRK A"}, trkBBtn{"TRK B"}, muteBtn{"MUTE"};
    juce::TextButton prevPageBtn{"<"}, nextPageBtn{">"};
    juce::TextButton clearTrkBtn{"CLR TRK"}, clearPtnBtn{"CLR PTN"};
    juce::TextButton stepOnBtn{"ON"};
    juce::Label pageLbl, stepLbl;
    juce::Slider lenSlider, swingSlider, transpSlider;
    juce::Slider velSlider, gateSlider, ratchSlider, chanceSlider;
    juce::Label lenLbl{"", "LEN"}, divLbl{"", "DIV"}, swingLbl{"", "SWING"}, transpLbl{"", "TRANSP"};
    juce::Label noteLbl{"", "NOTE"}, velLbl{"", "VEL"}, gateLbl{"", "GATE"}, ratchLbl{"", "RATCH"}, chanceLbl{"", "CH%"};
    StepGridComponent grid;
};
