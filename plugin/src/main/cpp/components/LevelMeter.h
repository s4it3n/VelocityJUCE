#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <atomic>

/** Vertical peak bar. The atomic is owned by PluginProcessor. */
class LevelMeterView final : public juce::Component,
                             private juce::Timer
{
public:
    LevelMeterView();
    ~LevelMeterView() override;

    void setPeakSource (const std::atomic<float>* peakIn);
    void setCaption (const juce::String& captionIn);

    void paint (juce::Graphics& g) override;

private:
    void timerCallback() override;

    const std::atomic<float>* peak = nullptr;
    juce::String caption { "OUT" };
    float display = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LevelMeterView)
};
