#include "LevelMeter.h"
#include <velocity/velocity.h>

LevelMeterView::LevelMeterView()
{
    setOpaque (true);
    startTimerHz (refreshHz);
}

LevelMeterView::~LevelMeterView()
{
    stopTimer();
}

void LevelMeterView::setPeakSource (std::atomic<float>* peakIn)
{
    peak = peakIn;
}

void LevelMeterView::setCaption (const juce::String& captionIn)
{
    caption = captionIn;
}

void LevelMeterView::timerCallback()
{
    // True peak since last tick (audio accumulates; UI clears).
    const float target = peak != nullptr
        ? peak->exchange (0.0f, std::memory_order_relaxed)
        : 0.0f;

    if (target >= display)
    {
        display = target; // instant attack
    }
    else if (display > 0.0f)
    {
        const float db = juce::Decibels::gainToDecibels (display, -100.0f);
        const float nextDb = db - releaseDbPerSecond / (float) refreshHz;
        display = nextDb <= -100.0f ? 0.0f
                                    : juce::Decibels::decibelsToGain (nextDb);
    }

    repaint();
}

void LevelMeterView::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xFF18191B));

    auto bounds = getLocalBounds().reduced (4);
    auto captionArea = bounds.removeFromBottom (16);
    auto meter = bounds.reduced (2, 0).toFloat();

    g.setColour (juce::Colour (0xFF2B2D30));
    g.fillRoundedRectangle (meter, 3.0f);

    const float db = juce::Decibels::gainToDecibels (display, -60.0f);
    const float level = juce::jlimit (0.0f, 1.0f, juce::jmap (db, -60.0f, 0.0f, 0.0f, 1.0f));
    auto fill = meter.withTop (meter.getBottom() - meter.getHeight() * level);

    g.setColour (level > 0.92f ? juce::Colour (0xFFE06C75) : juce::Colour (0xFF3574F0));
    g.fillRoundedRectangle (fill, 3.0f);

    g.setColour (juce::Colour (0xFFDFE1E5));
    g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
    g.drawText (caption, captionArea, juce::Justification::centred, false);
}

class LevelMeter final : public vj::Widget<LevelMeterView>
{
protected:
    juce::Rectangle<int> defaultBounds() const override { return { 0, 0, 36, 160 }; }

    void setup (const juce::XmlElement& element, vj::LayoutContext&) override
    {
        if (element.hasAttribute ("text"))
            view.setCaption (element.getStringAttribute ("text"));
    }
};

VELOCITY_COMPONENT (LevelMeter, "LevelMeter")
