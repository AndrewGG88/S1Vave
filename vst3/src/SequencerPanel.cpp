/* SPDX-License-Identifier: GPL-3.0-only */
#include "SequencerPanel.h"
#include "S2LookAndFeel.h"

static juce::String midiNoteName(int n)
{
    static const char* const NN[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    if (n <= 0) return "---";
    return juce::String(NN[n % 12]) + juce::String((n / 12) - 1);
}

StepGridComponent::StepGridComponent(S2VaveAudioProcessor& p, std::function<void(int)> onSelect)
    : proc(p), selectCb(std::move(onSelect))
{
}

void StepGridComponent::paint(juce::Graphics& g)
{
    int posA = 0, posB = 0;
    bool running = false;
    proc.getSeqPlayhead(posA, posB, running);
    auto tk = proc.getSeqTrack(trk);
    int ph = (running && tk.len > 0) ? ((trk ? posB : posA) % tk.len) : -1;

    auto b = getLocalBounds().toFloat();
    float sw = b.getWidth() / 16.0f;
    for (int i = 0; i < 16; ++i)
    {
        int idx = page * 16 + i;
        bool valid = idx < tk.len;
        auto st = proc.getSeqStep(trk, idx);
        bool hasNote = valid && st.note[0] > 0 && !(st.ratch & 0x80);
        bool isPh = (idx == ph);
        bool isSel = (idx == sel);

        juce::Rectangle<float> r(b.getX() + i * sw + 2.0f, b.getY() + 2.0f, sw - 4.0f, b.getHeight() - 4.0f);
        juce::Colour bg = !valid ? juce::Colour(0xff131518)
                        : hasNote ? (trk ? S2Col::blue.darker(0.3f) : S2Col::teal.darker(0.3f))
                        : juce::Colour(0xff23272c);
        if (isPh) bg = S2Col::orange;
        g.setColour(bg);
        g.fillRoundedRectangle(r, 4.0f);
        g.setColour(isSel ? juce::Colours::white : (hasNote ? (trk ? S2Col::blue : S2Col::teal) : S2Col::panelBorder));
        g.drawRoundedRectangle(r, 4.0f, isSel ? 2.0f : 1.0f);

        g.setColour(isPh ? juce::Colours::black : (valid ? S2Col::text : S2Col::textDim.withAlpha(0.5f)));
        g.setFont(10.0f);
        g.drawText(juce::String(idx + 1), r.withHeight(14.0f), juce::Justification::centred);
        if (hasNote)
        {
            g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
            g.drawText(midiNoteName(st.note[0]), r.withTrimmedTop(12.0f), juce::Justification::centred);
        }
    }
}

void StepGridComponent::mouseDown(const juce::MouseEvent& e)
{
    int col = juce::jlimit(0, 15, static_cast<int>(e.position.x / juce::jmax(1.0f, static_cast<float>(getWidth())) * 16.0f));
    int idx = page * 16 + col;
    sel = idx;
    if (e.mods.isRightButtonDown())
    {
        auto st = proc.getSeqStep(trk, idx);
        st.ratch = static_cast<uint8_t>(st.ratch ^ 0x80);
        proc.setSeqStep(trk, idx, st);
    }
    else if (e.getNumberOfClicks() >= 2)
    {
        auto st = proc.getSeqStep(trk, idx);
        if (st.note[0] == 0) { st.note[0] = 60; st.vel = 100; st.gate = 96; st.chance = 100; st.ratch &= 0x7F; }
        else st.note[0] = 0;
        proc.setSeqStep(trk, idx, st);
    }
    if (selectCb) selectCb(idx);
    repaint();
}

SequencerPanel::SequencerPanel(S2VaveAudioProcessor& p)
    : proc(p),
      grid(p, [this](int s) { selectedStep = s; loadStepControls(); })
{
    for (int i = 0; i < S2_NPAT; ++i) slotBox.addItem("PTN " + juce::String(i + 1), i + 1);
    slotBox.onChange = [this] {
        if (!updatingUi) proc.selectSeqSlot(slotBox.getSelectedId() - 1);
        refreshFromEngine();
    };
    addAndMakeVisible(slotBox);

    static const char* const divs[6] = {"1/4", "1/8", "1/16", "1/32", "1/8T", "1/16T"};
    for (int i = 0; i < 6; ++i) divBox.addItem(divs[i], i + 1);
    divBox.onChange = [this] { if (!updatingUi) applyTrackControls(); };
    addAndMakeVisible(divBox);

    noteBox.addItem("---", 1);
    for (int n = 1; n <= 127; ++n) noteBox.addItem(midiNoteName(n), n + 1);
    noteBox.onChange = [this] { if (!updatingUi) applyStepControls(); };
    addAndMakeVisible(noteBox);

    auto setupBtn = [this](juce::TextButton& b, bool toggle, std::function<void()> fn) {
        b.setClickingTogglesState(toggle);
        b.onClick = std::move(fn);
        addAndMakeVisible(b);
    };
    setupBtn(trkABtn, true, [this] {
        activeTrk = 0; proc.setSeqActiveTrack(0);
        trkABtn.setToggleState(true, juce::dontSendNotification);
        trkBBtn.setToggleState(false, juce::dontSendNotification);
        grid.setTrack(0); loadTrackControls(); loadStepControls();
    });
    setupBtn(trkBBtn, true, [this] {
        activeTrk = 1; proc.setSeqActiveTrack(1);
        trkABtn.setToggleState(false, juce::dontSendNotification);
        trkBBtn.setToggleState(true, juce::dontSendNotification);
        grid.setTrack(1); loadTrackControls(); loadStepControls();
    });
    trkABtn.setToggleState(true, juce::dontSendNotification);
    setupBtn(muteBtn, true, [this] { applyTrackControls(); });
    setupBtn(prevPageBtn, false, [this] {
        if (activePage > 0) { --activePage; grid.setPage(activePage); refreshFromEngine(); }
    });
    setupBtn(nextPageBtn, false, [this] {
        if (activePage < 15) { ++activePage; grid.setPage(activePage); refreshFromEngine(); }
    });
    setupBtn(clearTrkBtn, false, [this] { proc.clearSeq(activeTrk); refreshFromEngine(); });
    setupBtn(clearPtnBtn, false, [this] { proc.clearSeq(2); refreshFromEngine(); });
    setupBtn(stepOnBtn, true, [this] { applyStepControls(); });

    auto setupMini = [this](juce::Slider& s, double lo, double hi, double step) {
        s.setSliderStyle(juce::Slider::LinearBar);
        s.setRange(lo, hi, step);
        s.setColour(juce::Slider::trackColourId, S2Col::teal.withAlpha(0.45f));
        s.onValueChange = [this, &s] {
            if (updatingUi) return;
            if (&s == &lenSlider || &s == &swingSlider || &s == &transpSlider) applyTrackControls();
            else applyStepControls();
        };
        addAndMakeVisible(s);
    };
    setupMini(lenSlider, 0, 256, 1);
    setupMini(swingSlider, 50, 75, 1);
    setupMini(transpSlider, -24, 24, 1);
    setupMini(velSlider, 1, 127, 1);
    setupMini(gateSlider, 1, 127, 1);
    setupMini(ratchSlider, 1, 4, 1);
    setupMini(chanceSlider, 0, 100, 1);

    for (auto* l : {&pageLbl, &stepLbl, &lenLbl, &divLbl, &swingLbl, &transpLbl, &noteLbl, &velLbl, &gateLbl, &ratchLbl, &chanceLbl})
    {
        l->setFont(juce::FontOptions(10.0f));
        l->setColour(juce::Label::textColourId, S2Col::textDim);
        l->setJustificationType(juce::Justification::centred);
        addAndMakeVisible(l);
    }

    addAndMakeVisible(grid);
    refreshFromEngine();
}

void SequencerPanel::paint(juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat();
    g.setColour(S2Col::panelBg);
    g.fillRoundedRectangle(r, 6.0f);
    g.setColour(S2Col::panelBorder);
    g.drawRoundedRectangle(r, 6.0f, 1.0f);

    g.setColour(S2Col::blue);
    g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
    g.drawText("STEP SEQUENCER (TRACK A / B, 256 SHARED STEPS)", 12, 6, 360, 18, juce::Justification::centredLeft);
}

void SequencerPanel::resized()
{
    int w = getWidth();
    int y1 = 26;
    slotBox.setBounds(10, y1, 74, 22);
    trkABtn.setBounds(90, y1, 52, 22);
    trkBBtn.setBounds(145, y1, 52, 22);
    muteBtn.setBounds(202, y1, 48, 22);

    lenLbl.setBounds(258, y1, 26, 22);     lenSlider.setBounds(284, y1, 46, 22);
    divLbl.setBounds(336, y1, 24, 22);     divBox.setBounds(360, y1, 60, 22);
    swingLbl.setBounds(426, y1, 38, 22);   swingSlider.setBounds(464, y1, 42, 22);
    transpLbl.setBounds(512, y1, 44, 22);  transpSlider.setBounds(556, y1, 42, 22);

    prevPageBtn.setBounds(w - 230, y1, 24, 22);
    pageLbl.setBounds(w - 204, y1, 46, 22);
    nextPageBtn.setBounds(w - 156, y1, 24, 22);
    clearTrkBtn.setBounds(w - 126, y1, 58, 22);
    clearPtnBtn.setBounds(w - 64, y1, 56, 22);

    grid.setBounds(10, 54, w - 20, 44);

    int y2 = 104;
    stepLbl.setBounds(10, y2, 62, 22);
    stepOnBtn.setBounds(76, y2, 42, 22);
    noteLbl.setBounds(126, y2, 34, 22);    noteBox.setBounds(160, y2, 68, 22);
    velLbl.setBounds(238, y2, 26, 22);     velSlider.setBounds(264, y2, 54, 22);
    gateLbl.setBounds(328, y2, 32, 22);    gateSlider.setBounds(360, y2, 54, 22);
    ratchLbl.setBounds(424, y2, 38, 22);   ratchSlider.setBounds(462, y2, 40, 22);
    chanceLbl.setBounds(512, y2, 28, 22);  chanceSlider.setBounds(540, y2, 54, 22);
}

void SequencerPanel::loadTrackControls()
{
    updatingUi = true;
    auto tk = proc.getSeqTrack(activeTrk);
    slotBox.setSelectedId(proc.getSeqSlot() + 1, juce::dontSendNotification);
    lenSlider.setValue(tk.len, juce::dontSendNotification);
    divBox.setSelectedId(tk.div + 1, juce::dontSendNotification);
    swingSlider.setValue(tk.swing, juce::dontSendNotification);
    transpSlider.setValue(tk.transp, juce::dontSendNotification);
    muteBtn.setToggleState(tk.mute != 0, juce::dontSendNotification);
    pageLbl.setText("PG " + juce::String(activePage + 1), juce::dontSendNotification);
    updatingUi = false;
}

void SequencerPanel::applyTrackControls()
{
    proc.setSeqTrack(activeTrk,
                     static_cast<int>(lenSlider.getValue()),
                     divBox.getSelectedId() - 1,
                     static_cast<int>(swingSlider.getValue()),
                     static_cast<int>(transpSlider.getValue()),
                     muteBtn.getToggleState() ? 1 : 0);
    grid.repaint();
}

void SequencerPanel::loadStepControls()
{
    updatingUi = true;
    auto st = proc.getSeqStep(activeTrk, selectedStep);
    stepLbl.setText("STEP " + juce::String(selectedStep + 1), juce::dontSendNotification);
    stepOnBtn.setToggleState(!(st.ratch & 0x80), juce::dontSendNotification);
    noteBox.setSelectedId(st.note[0] + 1, juce::dontSendNotification);
    velSlider.setValue(st.vel, juce::dontSendNotification);
    gateSlider.setValue(st.gate, juce::dontSendNotification);
    ratchSlider.setValue((st.ratch & 3) + 1, juce::dontSendNotification);
    chanceSlider.setValue(st.chance, juce::dontSendNotification);
    updatingUi = false;
}

void SequencerPanel::applyStepControls()
{
    auto st = proc.getSeqStep(activeTrk, selectedStep);
    st.note[0] = static_cast<uint8_t>(juce::jmax(0, noteBox.getSelectedId() - 1));
    st.vel = static_cast<uint8_t>(velSlider.getValue());
    st.gate = static_cast<uint8_t>(gateSlider.getValue());
    uint8_t r = static_cast<uint8_t>(juce::jlimit(0, 3, static_cast<int>(ratchSlider.getValue()) - 1));
    st.ratch = static_cast<uint8_t>((stepOnBtn.getToggleState() ? 0 : 0x80) | r);
    st.chance = static_cast<uint8_t>(chanceSlider.getValue());
    proc.setSeqStep(activeTrk, selectedStep, st);
    grid.repaint();
}

void SequencerPanel::refreshFromEngine()
{
    loadTrackControls();
    loadStepControls();
    grid.repaint();
}
