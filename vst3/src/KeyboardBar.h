/* SPDX-License-Identifier: GPL-3.0-only */
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"

class KeyboardBar final : public juce::Component
{
public:
    explicit KeyboardBar(S2VaveAudioProcessor& p);
    void paint(juce::Graphics& g) override;
    void resized() override;
    void syncFromEngine();

private:
    S2VaveAudioProcessor& proc;
    juce::MidiKeyboardComponent kb;
    juce::TextButton seqRecBtn{"SEQ REC"}, arpOnBtn{"ARP"}, arpHoldBtn{"HOLD"}, mutBtn{"MUT"}, rndBtn{"RND"};
    juce::ComboBox arpModeBox, arpRateBox, polyModeBox;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> arpOnAtt, arpHoldAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> arpModeAtt, arpRateAtt, polyModeAtt;
    juce::Label titleLbl{"", "VIRTUAL KEYBOARD (C2 - C4)"};
};
