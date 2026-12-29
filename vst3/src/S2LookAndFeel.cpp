/* SPDX-License-Identifier: GPL-3.0-only */
#include "S2LookAndFeel.h"

S2LookAndFeel::S2LookAndFeel()
{
    setColour(juce::ResizableWindow::backgroundColourId, S2Col::bg);
    setColour(juce::Label::textColourId, S2Col::text);
    setColour(juce::ComboBox::backgroundColourId, S2Col::selectBg);
    setColour(juce::ComboBox::textColourId, S2Col::text);
    setColour(juce::ComboBox::outlineColourId, S2Col::btnBorder);
    setColour(juce::ComboBox::arrowColourId, juce::Colour(0xffb8c2cc));
    setColour(juce::PopupMenu::backgroundColourId, S2Col::panelBg);
    setColour(juce::PopupMenu::textColourId, S2Col::text);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, S2Col::teal.withAlpha(0.35f));
    setColour(juce::TextButton::buttonColourId, S2Col::btnBg);
    setColour(juce::TextButton::buttonOnColourId, S2Col::teal);
    setColour(juce::TextButton::textColourOffId, S2Col::text);
    setColour(juce::TextButton::textColourOnId, juce::Colour(0xff111111));
    setColour(juce::TextEditor::backgroundColourId, S2Col::segBg);
    setColour(juce::TextEditor::textColourId, S2Col::text);
    setColour(juce::TextEditor::outlineColourId, S2Col::teal);
    setColour(juce::Slider::rotarySliderFillColourId, S2Col::teal);
    setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    setColour(juce::Slider::textBoxBackgroundColourId, S2Col::valBg);
    setColour(juce::Slider::textBoxOutlineColourId, S2Col::graphBorder);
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

    /* Subtle outer drop shadow matching VIBE FM .knob */
    g.setColour(juce::Colours::black.withAlpha(0.52f));
    g.fillEllipse(cx - radius, cy - radius + 1.8f, radius * 2.0f, radius * 2.0f);

    /* Dark outer ring backing */
    g.setColour(juce::Colour(0xff2a2f35));
    g.drawEllipse(cx - radius - 0.5f, cy - radius - 0.5f, (radius + 0.5f) * 2.0f, (radius + 0.5f) * 2.0f, 1.0f);

    /* 270 deg inactive LED collar */
    juce::Path bgArc;
    bgArc.addCentredArc(cx, cy, radius - 1.5f, radius - 1.5f, 0.0f, startAngle, endAngle, true);
    g.setColour(juce::Colour(0xff252a30));
    g.strokePath(bgArc, juce::PathStrokeType(3.6f, juce::PathStrokeType::curved, juce::PathStrokeType::butt));

    /* Active LED arc with soft outer accent glow */
    if (sliderPos > 0.002f)
    {
        juce::Path fgArc;
        fgArc.addCentredArc(cx, cy, radius - 1.5f, radius - 1.5f, 0.0f, startAngle, angle, true);
        g.setColour(accent.withAlpha(0.22f));
        g.strokePath(fgArc, juce::PathStrokeType(6.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour(accent);
        g.strokePath(fgArc, juce::PathStrokeType(3.6f, juce::PathStrokeType::curved, juce::PathStrokeType::butt));
    }

    /* Inner 3D radial-gradient cap */
    float bodyR = radius - 4.4f;
    if (bodyR > 4.0f)
    {
        juce::ColourGradient grad(juce::Colour(0xff2c3138), cx - bodyR * 0.30f, cy - bodyR * 0.40f,
                                  juce::Colour(0xff111316), cx + bodyR * 0.65f, cy + bodyR * 0.70f, true);
        g.setGradientFill(grad);
        g.fillEllipse(cx - bodyR, cy - bodyR, bodyR * 2.0f, bodyR * 2.0f);

        /* Tinted inner rim (color-mix accent 50% with #24282c) */
        g.setColour(accent.interpolatedWith(juce::Colour(0xff24282c), 0.50f));
        g.drawEllipse(cx - bodyR, cy - bodyR, bodyR * 2.0f, bodyR * 2.0f, 1.0f);

        /* Subtle top-left specular highlight */
        juce::Path spec;
        spec.addCentredArc(cx, cy, bodyR - 1.0f, bodyR - 1.0f, 0.0f, -1.2f, 0.45f, true);
        g.setColour(juce::Colours::white.withAlpha(0.09f));
        g.strokePath(spec, juce::PathStrokeType(1.0f));

        /* Glowing accent pointer needle */
        float ph = juce::jmax(5.0f, bodyR * 0.56f);
        juce::Path glow;
        glow.addRoundedRectangle(-1.8f, -bodyR + 1.5f, 3.6f, ph + 1.0f, 1.4f);
        glow.applyTransform(juce::AffineTransform::rotation(angle).translated(cx, cy));
        g.setColour(accent.withAlpha(0.40f));
        g.fillPath(glow);

        juce::Path p;
        p.addRoundedRectangle(-1.05f, -bodyR + 2.0f, 2.1f, ph, 1.0f);
        p.applyTransform(juce::AffineTransform::rotation(angle).translated(cx, cy));
        g.setColour(accent);
        g.fillPath(p);
    }
}

void S2LookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                         const juce::Colour& bgCol, bool over, bool down)
{
    auto r = button.getLocalBounds().toFloat().reduced(0.5f);
    bool on = button.getToggleState();

    juce::Colour fill = on ? button.findColour(juce::TextButton::buttonOnColourId) : bgCol;
    juce::Colour border = on ? S2Col::tealBright : S2Col::btnBorder;

    if (down)
    {
        fill = on ? fill.brighter(0.10f) : S2Col::teal;
        border = S2Col::tealBright;
    }
    else if (over)
    {
        fill = on ? fill.brighter(0.10f) : juce::Colour(0xff32373e);
        border = on ? S2Col::tealBright : S2Col::teal;
    }

    g.setColour(fill);
    g.fillRoundedRectangle(r, 4.0f);
    g.setColour(border);
    g.drawRoundedRectangle(r, 4.0f, 1.0f);
}

void S2LookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool,
                                 int, int, int, int, juce::ComboBox& box)
{
    auto r = juce::Rectangle<float>(0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height)).reduced(0.5f);
    g.setColour(box.findColour(juce::ComboBox::backgroundColourId));
    g.fillRoundedRectangle(r, 4.0f);
    g.setColour(box.isMouseOverOrDragging() ? S2Col::teal : box.findColour(juce::ComboBox::outlineColourId));
    g.drawRoundedRectangle(r, 4.0f, 1.0f);

    float ax = static_cast<float>(width) - 11.5f;
    float ay = static_cast<float>(height) * 0.5f;
    juce::Path chev;
    chev.startNewSubPath(ax - 3.6f, ay - 1.8f);
    chev.lineTo(ax, ay + 2.0f);
    chev.lineTo(ax + 3.6f, ay - 1.8f);
    g.setColour(box.findColour(juce::ComboBox::arrowColourId));
    g.strokePath(chev, juce::PathStrokeType(1.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

juce::Label* S2LookAndFeel::createSliderTextBox(juce::Slider& slider)
{
    auto* lbl = juce::LookAndFeel_V4::createSliderTextBox(slider);
    lbl->setFont(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(), 9.5f, juce::Font::bold));
    lbl->setJustificationType(juce::Justification::centred);
    lbl->setColour(juce::Label::backgroundColourId, S2Col::valBg);
    lbl->setColour(juce::Label::textColourId, juce::Colours::white);
    lbl->setColour(juce::Label::outlineColourId, S2Col::graphBorder);
    return lbl;
}

void S2LookAndFeel::drawLabel(juce::Graphics& g, juce::Label& label)
{
    auto bgCol = label.findColour(juce::Label::backgroundColourId);
    if (bgCol == S2Col::valBg)
    {
        auto b = label.getLocalBounds().toFloat().reduced(6.0f, 0.5f);
        if (b.getWidth() < 28.0f) b = label.getLocalBounds().toFloat().reduced(1.0f, 0.5f);
        g.setColour(S2Col::valBg);
        g.fillRoundedRectangle(b, 3.0f);
        g.setColour(S2Col::graphBorder);
        g.drawRoundedRectangle(b, 3.0f, 1.0f);

        if (!label.isBeingEdited())
        {
            g.setColour(label.findColour(juce::Label::textColourId).withMultipliedAlpha(label.isEnabled() ? 1.0f : 0.5f));
            g.setFont(getLabelFont(label));
            g.drawText(label.getText(), b.reduced(2.0f, 0.0f), label.getJustificationType(), false);
        }
        return;
    }

    juce::LookAndFeel_V4::drawLabel(g, label);
}
