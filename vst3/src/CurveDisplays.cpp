/* SPDX-License-Identifier: GPL-3.0-only */
#include "CurveDisplays.h"
#include "S2LookAndFeel.h"

CurveDisplayComponent::CurveDisplayComponent(S2VaveAudioProcessor& p, Kind k, juce::Colour col)
    : proc(p), kind(k), colour(col)
{
}

void CurveDisplayComponent::paint(juce::Graphics& g)
{
    auto b = getLocalBounds().toFloat();
    g.setColour(S2Col::graphBg);
    g.fillRoundedRectangle(b, 4.0f);
    g.setColour(S2Col::graphBorder);
    g.drawRoundedRectangle(b, 4.0f, 1.0f);

    float pts[64]{};
    int n = 0;
    if (kind == Kind::Filter) n = proc.getFilterCurve(pts, 48);
    else if (kind == Kind::Env) n = proc.getEnvCurve(pts, 48);
    else n = proc.getLfoCurve(pts, 48);
    if (n < 2) return;

    auto inner = b.reduced(4.0f, 5.0f);
    juce::Path stroke, fill;
    for (int i = 0; i < n; ++i)
    {
        float x = inner.getX() + (static_cast<float>(i) / static_cast<float>(n - 1)) * inner.getWidth();
        float y = inner.getBottom() - juce::jlimit(0.0f, 1.0f, pts[i]) * inner.getHeight();
        if (i == 0)
        {
            stroke.startNewSubPath(x, y);
            fill.startNewSubPath(x, inner.getBottom());
            fill.lineTo(x, y);
        }
        else
        {
            stroke.lineTo(x, y);
            fill.lineTo(x, y);
        }
    }
    fill.lineTo(inner.getRight(), inner.getBottom());
    fill.closeSubPath();

    g.setColour(colour.withAlpha(0.18f));
    g.fillPath(fill);
    g.setColour(colour);
    g.strokePath(stroke, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

OscDrawComponent::OscDrawComponent(S2VaveAudioProcessor& p) : proc(p) {}

void OscDrawComponent::paint(juce::Graphics& g)
{
    auto b = getLocalBounds().toFloat();
    g.setColour(S2Col::graphBg);
    g.fillRoundedRectangle(b, 4.0f);
    g.setColour(S2Col::graphBorder);
    g.drawRoundedRectangle(b, 4.0f, 1.0f);

    int16_t dt[16]{};
    proc.getDrawTable(dt);

    float midY = b.getCentreY();
    g.setColour(juce::Colours::white.withAlpha(0.12f));
    g.drawHorizontalLine(static_cast<int>(midY), b.getX() + 4.0f, b.getRight() - 4.0f);

    auto inner = b.reduced(6.0f, 6.0f);
    float bw = inner.getWidth() / 16.0f;
    for (int i = 0; i < 16; ++i)
    {
        float val = juce::jlimit(-1.0f, 1.0f, static_cast<float>(dt[i]) / 32767.0f);
        float x = inner.getX() + i * bw + 2.0f;
        float w = bw - 4.0f;
        float h = std::fabs(val) * (inner.getHeight() * 0.5f);
        float y = val >= 0.0f ? (midY - h) : midY;
        g.setColour(S2Col::teal.withAlpha(0.85f));
        g.fillRoundedRectangle(x, y, w, juce::jmax(2.0f, h), 2.0f);
    }
}

void OscDrawComponent::paintBarAt(juce::Point<float> pos)
{
    auto inner = getLocalBounds().toFloat().reduced(6.0f, 6.0f);
    if (inner.getWidth() <= 0.0f || inner.getHeight() <= 0.0f) return;
    int idx = juce::jlimit(0, 15, static_cast<int>((pos.x - inner.getX()) / inner.getWidth() * 16.0f));
    float norm = 1.0f - 2.0f * ((pos.y - inner.getY()) / inner.getHeight());
    norm = juce::jlimit(-1.0f, 1.0f, norm);
    int16_t dt[16]{};
    proc.getDrawTable(dt);
    dt[idx] = static_cast<int16_t>(norm * 32767.0f);
    proc.setDrawTable(dt);
    repaint();
}

void OscDrawComponent::mouseDown(const juce::MouseEvent& e) { paintBarAt(e.position); }
void OscDrawComponent::mouseDrag(const juce::MouseEvent& e) { paintBarAt(e.position); }

void OscDrawComponent::applyPreset(int mode)
{
    int16_t dt[16]{};
    juce::Random rng;
    for (int i = 0; i < 16; ++i)
    {
        float v = 0.0f;
        if (mode == 0) v = -1.0f + (2.0f * i / 15.0f);
        else if (mode == 1) v = i < 8 ? 0.85f : -0.85f;
        else if (mode == 2) v = i < 8 ? (-1.0f + i * 0.25f) : (1.0f - (i - 8) * 0.25f);
        else if (mode == 3) v = rng.nextFloat() * 2.0f - 1.0f;
        else v = 0.0f;
        dt[i] = static_cast<int16_t>(v * 32767.0f);
    }
    proc.setDrawTable(dt);
    repaint();
}

OscChopComponent::OscChopComponent(S2VaveAudioProcessor& p) : proc(p) {}

void OscChopComponent::applyPreset(uint16_t mask)
{
    proc.setChopMask(target, mask);
    repaint();
}

void OscChopComponent::paint(juce::Graphics& g)
{
    auto b = getLocalBounds().toFloat();
    g.setColour(S2Col::graphBg);
    g.fillRoundedRectangle(b, 4.0f);
    g.setColour(S2Col::graphBorder);
    g.drawRoundedRectangle(b, 4.0f, 1.0f);

    uint16_t masks[4]{};
    proc.getChopMasks(masks);
    uint16_t m = masks[target & 3];

    auto inner = b.reduced(6.0f, 6.0f);
    float pw = inner.getWidth() / 16.0f;
    for (int i = 0; i < 16; ++i)
    {
        bool on = ((m >> i) & 1u) != 0;
        juce::Rectangle<float> pad(inner.getX() + i * pw + 2.0f, inner.getY(), pw - 4.0f, inner.getHeight());
        g.setColour(on ? S2Col::orange : juce::Colour(0xff25292e));
        g.fillRoundedRectangle(pad, 3.0f);
        g.setColour(on ? S2Col::orange.brighter(0.3f) : S2Col::panelBorder);
        g.drawRoundedRectangle(pad, 3.0f, 1.0f);
        g.setColour(on ? juce::Colours::black : S2Col::textDim);
        g.setFont(10.0f);
        g.drawText(juce::String(i + 1), pad, juce::Justification::centred);
    }
}

void OscChopComponent::mouseDown(const juce::MouseEvent& e)
{
    auto inner = getLocalBounds().toFloat().reduced(6.0f, 6.0f);
    if (inner.getWidth() <= 0.0f) return;
    int idx = juce::jlimit(0, 15, static_cast<int>((e.position.x - inner.getX()) / inner.getWidth() * 16.0f));
    uint16_t masks[4]{};
    proc.getChopMasks(masks);
    uint16_t m = static_cast<uint16_t>(masks[target & 3] ^ (1u << idx));
    proc.setChopMask(target, m);
    repaint();
}
