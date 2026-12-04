#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <atomic>

/** Log-frequency magnitude sketch of the resonant filter. Reads processor atomics. */
class FilterCurveView final : public juce::Component,
                              private juce::Timer
{
public:
    FilterCurveView();
    ~FilterCurveView() override;

    void setReadouts (const std::atomic<float>* cutoffIn,
                      const std::atomic<float>* resonanceIn,
                      const std::atomic<float>* typeIn);

    void paint (juce::Graphics& g) override;

private:
    void timerCallback() override;

    const std::atomic<float>* cutoffHz = nullptr;
    const std::atomic<float>* resonance = nullptr;
    const std::atomic<float>* filterType = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FilterCurveView)
};
