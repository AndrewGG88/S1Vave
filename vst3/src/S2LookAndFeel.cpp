/* SPDX-License-Identifier: GPL-3.0-only */
#include "S2LookAndFeel.h"

S2LookAndFeel::S2LookAndFeel()
{
    setColour(juce::ResizableWindow::backgroundColourId, S2Col::bg);
    setColour(juce::Label::textColourId, S2Col::text);
    setColour(juce::ComboBox::backgroundColourId, S2Col::segBg);
    setColour(juce::ComboBox::textColourId, S2Col::text);
    setColour(juce::ComboBox::outlineColourId, S2Col::panelBorder);
    setColour(juce::ComboBox::arrowColourId, S2Col::teal);
    setColour(juce::PopupMenu::backgroundColourId, S2Col::panelBg);
    setColour(juce::PopupMenu::textColourId, S2Col::text);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, S2Col::teal.withAlpha(0.35f));
    setColour(juce::TextButton::buttonColourId, juce::Colour(0xff23272c));
    setColour(juce::TextButton::buttonOnColourId, S2Col::teal.darker(0.25f));
    setColour(juce::TextButton::textColourOffId, S2Col::text);
    setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    setColour(juce::TextEditor::backgroundColourId, S2Col::segBg);
    setColour(juce::TextEditor::textColourId, S2Col::text);
    setColour(juce::TextEditor::outlineColourId, S2Col::teal);
    setColour(juce::Slider::rotarySliderFillColourId, S2Col::teal);
    setColour(juce::Slider::textBoxTextColourId, S2Col::text);
    setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
}

void S2LookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h,
                                     float sliderPos, float startAngle, float endAngle,
                                     juce::Slider& slider)
{
    auto bounds = juce::Rectangle<float>(static_cast<float>(x), static_cast<float>(y),
                                         static_cast<float>(w), static_cast<float>(h)).reduced(3.0f);
    float radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.5f;
    float cx = bounds.getCentreX();
    float cy = bounds.getCentreY();
    float angle = startAngle + sliderPos * (endAngle - startAngle);

    auto accent = slider.findColour(juce::Slider::rotarySliderFillColourId);

    /* Background LED arc */
    juce::Path bgArc;
    bgArc.addCentredArc(cx, cy, radius, radius, 0.0f, startAngle, endAngle, true);
    g.setColour(juce::Colour(0xff2c3138));
    g.strokePath(bgArc, juce::PathStrokeType(3.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    /* Active LED arc */
    juce::Path fgArc;
    fgArc.addCentredArc(cx, cy, radius, radius, 0.0f, startAngle, angle, true);
    g.setColour(accent);
    g.strokePath(fgArc, juce::PathStrokeType(3.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    /* Knob body */
    float bodyR = radius - 4.2f;
    if (bodyR > 4.0f)
    {
        juce::ColourGradient grad(juce::Colour(0xff2d3238), cx - bodyR, cy - bodyR,
                                  juce::Colour(0xff101214), cx + bodyR, cy + bodyR, false);
        g.setGradientFill(grad);
        g.fillEllipse(cx - bodyR, cy - bodyR, bodyR * 2.0f, bodyR * 2.0f);
        g.setColour(juce::Colour(0xff0a0b0d));
        g.drawEllipse(cx - bodyR, cy - bodyR, bodyR * 2.0f, bodyR * 2.0f, 1.0f);

        /* Pointer */
        juce::Path p;
        p.addRoundedRectangle(-1.25f, -bodyR + 2.0f, 2.5f, bodyR * 0.55f, 1.0f);
        p.applyTransform(juce::AffineTransform::rotation(angle).translated(cx, cy));
        g.setColour(juce::Colours::white.withAlpha(0.92f));
        g.fillPath(p);
    }
}

void S2LookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                         const juce::Colour& bgCol, bool over, bool down)
{
    auto r = button.getLocalBounds().toFloat().reduced(0.5f);
    auto col = bgCol;
    if (button.getToggleState())
        col = button.findColour(juce::TextButton::buttonOnColourId);
    if (down) col = col.brighter(0.18f);
    else if (over) col = col.brighter(0.08f);
    g.setColour(col);
    g.fillRoundedRectangle(r, 4.0f);
    g.setColour(button.getToggleState() ? col.brighter(0.35f) : S2Col::panelBorder);
    g.drawRoundedRectangle(r, 4.0f, 1.0f);
}

void S2LookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool,
                                 int, int, int, int, juce::ComboBox& box)
{
    auto r = juce::Rectangle<float>(0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height)).reduced(0.5f);
    g.setColour(box.findColour(juce::ComboBox::backgroundColourId));
    g.fillRoundedRectangle(r, 4.0f);
    g.setColour(box.findColour(juce::ComboBox::outlineColourId));
    g.drawRoundedRectangle(r, 4.0f, 1.0f);

    float ax = static_cast<float>(width) - 12.0f;
    float ay = static_cast<float>(height) * 0.5f;
    juce::Path tri;
    tri.addTriangle(ax - 3.5f, ay - 2.0f, ax + 3.5f, ay - 2.0f, ax, ay + 3.0f);
    g.setColour(box.findColour(juce::ComboBox::arrowColourId));
    g.fillPath(tri);
}
