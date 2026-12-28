/* SPDX-License-Identifier: GPL-3.0-only */
#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

class CurveDisplayComponent final : public juce::Component
{
public:
    enum class Kind { Filter, Env, Lfo };

    CurveDisplayComponent(S2VaveAudioProcessor& p, Kind k, juce::Colour col);
    void paint(juce::Graphics& g) override;

private:
    S2VaveAudioProcessor& proc;
    Kind kind;
    juce::Colour colour;
};

class OscDrawComponent final : public juce::Component
{
public:
    explicit OscDrawComponent(S2VaveAudioProcessor& p);
    void paint(juce::Graphics& g) override;
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;
    void applyPreset(int mode); /* 0=SAW, 1=SQR, 2=TRI, 3=RND, 4=CLR */

private:
    void paintBarAt(juce::Point<float> pos);
    S2VaveAudioProcessor& proc;
};

class OscChopComponent final : public juce::Component
{
public:
    explicit OscChopComponent(S2VaveAudioProcessor& p);
    void setTarget(int t) { target = juce::jlimit(0, 3, t); repaint(); }
    int getTarget() const { return target; }
    void applyPreset(uint16_t mask);
    void paint(juce::Graphics& g) override;
    void mouseDown(const juce::MouseEvent& e) override;

private:
    S2VaveAudioProcessor& proc;
    int target = 0;
};
