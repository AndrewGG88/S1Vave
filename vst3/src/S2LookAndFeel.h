/* SPDX-License-Identifier: GPL-3.0-only */
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace S2Col
{
    inline const juce::Colour bg          { 0xff141618 };
    inline const juce::Colour headerBg    { 0xff111315 };
    inline const juce::Colour panelBg     { 0xff1b1e21 };
    inline const juce::Colour panelTop    { 0xff1f2328 };
    inline const juce::Colour panelBot    { 0xff171a1e };
    inline const juce::Colour panelBorder { 0xff2b3036 };
    inline const juce::Colour btnBg       { 0xff25292e };
    inline const juce::Colour btnBorder   { 0xff3a3f45 };
    inline const juce::Colour selectBg    { 0xff1e2226 };
    inline const juce::Colour teal        { 0xff00b887 };
    inline const juce::Colour tealBright  { 0xff1cd69d };
    inline const juce::Colour orange      { 0xffff6b18 };
    inline const juce::Colour blue        { 0xff3fa9f5 };
    inline const juce::Colour gold        { 0xffffd424 };
    inline const juce::Colour text        { 0xffe0e4e8 };
    inline const juce::Colour textDim     { 0xff7f8c8d };
    inline const juce::Colour segBg       { 0xff08090a };
    inline const juce::Colour segBorder   { 0xff331515 };
    inline const juce::Colour segRed      { 0xffff3333 };
    inline const juce::Colour valBg       { 0xff111315 };
    inline const juce::Colour graphBg     { 0xff0e1012 };
    inline const juce::Colour graphBorder { 0xff23272b };
}

class S2LookAndFeel final : public juce::LookAndFeel_V4
{
public:
    S2LookAndFeel();

    void drawRotarySlider(juce::Graphics&, int x, int y, int w, int h,
                          float sliderPos, float startAngle, float endAngle,
                          juce::Slider&) override;
    void drawButtonBackground(juce::Graphics&, juce::Button&, const juce::Colour&,
                              bool isMouseOver, bool isButtonDown) override;
    void drawComboBox(juce::Graphics&, int width, int height, bool isButtonDown,
                      int buttonX, int buttonY, int buttonW, int buttonH,
                      juce::ComboBox&) override;
    juce::Label* createSliderTextBox(juce::Slider&) override;
    void drawLabel(juce::Graphics&, juce::Label&) override;
};
