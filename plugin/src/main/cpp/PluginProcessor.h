#pragma once

#include <velocity/velocity.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>

#if defined (PAMPLEJUCE_IPP)
 #include "ipps.h"
#endif

/** Plugin logic: parameters + DSP. JUCE boilerplate lives in vj::VelocityProcessor.
    You can still override any juce::AudioProcessor method. */
class PluginProcessor final : public vj::VelocityProcessor
{
public:
    PluginProcessor();

    juce::AudioProcessorEditor* createEditor() override;

    std::atomic<float> inputPeak { 0.0f };
    std::atomic<float> outputPeak { 0.0f };
    std::atomic<float> cutoffHz { 1000.0f };
    std::atomic<float> resonanceAmount { 0.707f };
    std::atomic<float> filterTypeIndex { 0.0f };

private:
    void prepare (const juce::dsp::ProcessSpec& spec) override;
    void processAudio (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) override;

    void updateNotchCoefficients (float cutoff, float resonance);
    float processNotchSample (int channel, float input) noexcept;

    std::atomic<float>* driveParam = nullptr;
    std::atomic<float>* clipModeParam = nullptr;
    std::atomic<float>* cutoffParam = nullptr;
    std::atomic<float>* resonanceParam = nullptr;
    std::atomic<float>* filterTypeParam = nullptr;
    std::atomic<float>* mixParam = nullptr;
    std::atomic<float>* gainParam = nullptr;
    std::atomic<float>* bypassParam = nullptr;

    juce::dsp::Oversampling<float> oversampling { 2, 1,
                                                  juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR,
                                                  true, true };
    juce::dsp::StateVariableTPTFilter<float> filter;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::None> dryDelay;
    juce::AudioBuffer<float> dryBuffer;

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> mixSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> gainSmooth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> bypassSmooth;

    std::array<float, 2> notchS1 { 0.0f, 0.0f };
    std::array<float, 2> notchS2 { 0.0f, 0.0f };
    float notchG = 0.0f;
    float notchH = 1.0f;
    float notchR2 = 1.0f;
    double oversampledRate = 88200.0;
    int preparedSamples = 0;
    int activeType = -1;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginProcessor)
};
