/* SPDX-License-Identifier: GPL-3.0-only */
#include "KeyboardBar.h"
#include "S2LookAndFeel.h"

KeyboardBar::KeyboardBar(S2VaveAudioProcessor& p)
    : proc(p),
      kb(p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    kb.setAvailableRange(36, 60); /* C2..C4 */
    kb.setLowestVisibleKey(36);
    kb.setKeyWidth(36.0f);
    addAndMakeVisible(kb);

    titleLbl.setFont(juce::FontOptions(10.0f, juce::Font::bold));
    titleLbl.setColour(juce::Label::textColourId, S2Col::textDim);
    addAndMakeVisible(titleLbl);

    seqRecBtn.setClickingTogglesState(true);
    seqRecBtn.setColour(juce::TextButton::buttonOnColourId, S2Col::segRed.darker(0.25f));
    seqRecBtn.onClick = [this] { proc.setSeqRec(seqRecBtn.getToggleState()); };
    addAndMakeVisible(seqRecBtn);

    arpOnBtn.setClickingTogglesState(true);
    arpHoldBtn.setClickingTogglesState(true);
    addAndMakeVisible(arpOnBtn);
    addAndMakeVisible(arpHoldBtn);
    addAndMakeVisible(arpModeBox);
    addAndMakeVisible(arpRateBox);
    addAndMakeVisible(polyModeBox);

    mutBtn.onClick = [this] { proc.mutateLivePatch(); };
    addAndMakeVisible(mutBtn);
    rndBtn.onClick = [this] { proc.randomizeLivePatch(); };
    addAndMakeVisible(rndBtn);

    auto fillChoice = [this](const char* id, juce::ComboBox& box) {
        int idx = s2_param_by_id(id);
        s2_param_info_t meta{};
        if (idx >= 0 && s2_param_meta(idx, &meta) && meta.choices)
            for (int k = 0; k < meta.n_choices; ++k)
                box.addItem(meta.choices[k], k + 1);
    };
    fillChoice("arp_mode", arpModeBox);
    fillChoice("arp_rate", arpRateBox);
    fillChoice("poly_mode", polyModeBox);

    if (proc.apvts.getParameter("arp_on"))
        arpOnAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.apvts, "arp_on", arpOnBtn);
    if (proc.apvts.getParameter("arp_hold"))
        arpHoldAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(proc.apvts, "arp_hold", arpHoldBtn);
    if (proc.apvts.getParameter("arp_mode"))
        arpModeAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(proc.apvts, "arp_mode", arpModeBox);
    if (proc.apvts.getParameter("arp_rate"))
        arpRateAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(proc.apvts, "arp_rate", arpRateBox);
    if (proc.apvts.getParameter("poly_mode"))
        polyModeAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(proc.apvts, "poly_mode", polyModeBox);
}

void KeyboardBar::paint(juce::Graphics& g)
{
    g.fillAll(S2Col::headerBg);
    g.setColour(S2Col::panelBorder);
    g.drawHorizontalLine(0, 0.0f, static_cast<float>(getWidth()));
}

void KeyboardBar::resized()
{
    int w = getWidth();
    titleLbl.setBounds(10, 4, 210, 22);
    seqRecBtn.setBounds(222, 4, 72, 22);

    int rx = w - 10;
    rndBtn.setBounds(rx - 48, 4, 48, 22); rx -= 54;
    mutBtn.setBounds(rx - 48, 4, 48, 22); rx -= 54;
    polyModeBox.setBounds(rx - 82, 4, 82, 22); rx -= 88;
    arpRateBox.setBounds(rx - 68, 4, 68, 22); rx -= 74;
    arpModeBox.setBounds(rx - 74, 4, 74, 22); rx -= 80;
    arpHoldBtn.setBounds(rx - 52, 4, 52, 22); rx -= 58;
    arpOnBtn.setBounds(rx - 48, 4, 48, 22);

    float kw = static_cast<float>(w - 20) / 15.0f; /* 15 white keys C2..C4 */
    kb.setKeyWidth(juce::jlimit(28.0f, 96.0f, kw));
    kb.setBounds(10, 30, w - 20, getHeight() - 36);
}

void KeyboardBar::syncFromEngine()
{
    seqRecBtn.setToggleState(proc.getSeqRec(), juce::dontSendNotification);
}
