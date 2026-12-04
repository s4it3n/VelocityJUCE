#include "FilterCurve.h"
#include <velocity/velocity.h>
#include <cmath>

namespace
{
    float magnitudeForMode (float freqHz, float cutoffHz, float q, int mode)
    {
        const float cutoff = juce::jmax (20.0f, cutoffHz);
        const float resonance = juce::jmax (0.1f, q);
        const float w = freqHz / cutoff;
        const float w2 = w * w;
        const float bw = w / resonance;
        const float denom = std::sqrt ((1.0f - w2) * (1.0f - w2) + bw * bw);

        float mag = 0.0f;

        switch (mode)
        {
            case 1:  mag = bw / denom; break;
            case 2:  mag = w2 / denom; break;
            case 3:  mag = std::abs (1.0f - w2) / denom; break;
            default: mag = 1.0f / denom; break;
        }

        return mag;
    }
}

FilterCurveView::FilterCurveView()
{
    setOpaque (true);
    startTimerHz (30);
}

FilterCurveView::~FilterCurveView()
{
    stopTimer();
}

void FilterCurveView::setReadouts (const std::atomic<float>* cutoffIn,
                                   const std::atomic<float>* resonanceIn,
                                   const std::atomic<float>* typeIn)
{
    cutoffHz = cutoffIn;
    resonance = resonanceIn;
    filterType = typeIn;
}

void FilterCurveView::timerCallback()
{
    repaint();
}

void FilterCurveView::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (8.0f);
    g.fillAll (juce::Colour (0xFF18191B));

    g.setColour (juce::Colour (0xFF2B2D30));

    for (int db : { -24, -12, 0, 12 })
    {
        const float y = juce::jmap ((float) db, -48.0f, 18.0f, bounds.getBottom(), bounds.getY());
        g.drawHorizontalLine (juce::roundToInt (y), bounds.getX(), bounds.getRight());
    }

    const float cutoff = cutoffHz != nullptr ? cutoffHz->load() : 1000.0f;
    const float q = resonance != nullptr ? resonance->load() : 0.707f;
    const int mode = filterType != nullptr ? juce::roundToInt (filterType->load()) : 0;

    juce::Path curve;
    constexpr int points = 128;

    for (int i = 0; i < points; ++i)
    {
        const float t = (float) i / (float) (points - 1);
        const float freq = 20.0f * std::pow (1000.0f, t);
        const float db = juce::Decibels::gainToDecibels (magnitudeForMode (freq, cutoff, q, mode), -48.0f);
        const float x = juce::jmap (t, bounds.getX(), bounds.getRight());
        const float y = juce::jmap (juce::jlimit (-48.0f, 18.0f, db), -48.0f, 18.0f, bounds.getBottom(), bounds.getY());

        if (i == 0)
            curve.startNewSubPath (x, y);
        else
            curve.lineTo (x, y);
    }

    g.setColour (juce::Colour (0xFF3574F0));
    g.strokePath (curve, juce::PathStrokeType (2.0f));
}

class FilterCurve final : public vj::Widget<FilterCurveView>
{
protected:
    juce::Rectangle<int> defaultBounds() const override { return { 0, 0, 320, 160 }; }
};

VELOCITY_COMPONENT (FilterCurve, "FilterCurve")
