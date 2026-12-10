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

    void setPeakSource (std::atomic<float>* peakIn);
    void setCaption (const juce::String& captionIn);

    void paint (juce::Graphics& g) override;

private:
    void timerCallback() override;

    std::atomic<float>* peak = nullptr;
    juce::String caption { "OUT" };
    float display = 0.0f;

    static constexpr int refreshHz = 60;
    /** Fall rate when signal drops (0 dBFS → −60 dB in ~0.5 s). */
    static constexpr float releaseDbPerSecond = 120.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LevelMeterView)
};
