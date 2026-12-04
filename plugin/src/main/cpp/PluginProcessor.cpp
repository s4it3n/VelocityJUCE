#include "PluginProcessor.h"
#include "BinaryData.h"
#include "components/FilterCurve.h"
#include "components/LevelMeter.h"
#include <cmath>

namespace
{
    float foldSample (float x) noexcept
    {
        float y = std::remainder (x, 4.0f);

        if (y > 1.0f)
            y = 2.0f - y;
        else if (y < -1.0f)
            y = -2.0f - y;

        return y;
    }

    float shapeSample (float x, int mode) noexcept
    {
        switch (mode)
        {
            case 1:  return juce::jlimit (-1.0f, 1.0f, x);
            case 2:  return foldSample (x);
            default: return std::tanh (x);
        }
    }
}

PluginProcessor::PluginProcessor()
    : vj::VelocityProcessor ({
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "drive", 1 }, "Drive", 0.0f, 1.0f, 0.15f),
          std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "clipMode", 1 }, "Clip Mode",
              juce::StringArray { "Soft", "Hard", "Fold" }, 0),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "cutoff", 1 }, "Cutoff",
              juce::NormalisableRange<float> (20.0f, 20000.0f, 1.0f, 0.3f), 1000.0f),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "resonance", 1 }, "Resonance", 0.1f, 10.0f, 0.707f),
          std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "filterType", 1 }, "Filter Type",
              juce::StringArray { "Lowpass", "Bandpass", "Highpass", "Notch" }, 0),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "mix", 1 }, "Mix", 0.0f, 1.0f, 1.0f),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "gain", 1 }, "Gain", 0.0f, 1.0f, 0.8f),
          std::make_unique<juce::AudioParameterBool> (juce::ParameterID { "bypass", 1 }, "Bypass", false)
      })
{
    driveParam = apvts.getRawParameterValue ("drive");
    clipModeParam = apvts.getRawParameterValue ("clipMode");
    cutoffParam = apvts.getRawParameterValue ("cutoff");
    resonanceParam = apvts.getRawParameterValue ("resonance");
    filterTypeParam = apvts.getRawParameterValue ("filterType");
    mixParam = apvts.getRawParameterValue ("mix");
    gainParam = apvts.getRawParameterValue ("gain");
    bypassParam = apvts.getRawParameterValue ("bypass");
}

void PluginProcessor::prepare (const juce::dsp::ProcessSpec& spec)
{
    oversampledRate = spec.sampleRate * 2.0;
    preparedSamples = static_cast<int> (spec.maximumBlockSize);

    oversampling.initProcessing (spec.maximumBlockSize);
    oversampling.reset();

    juce::dsp::ProcessSpec oversampledSpec = spec;
    oversampledSpec.sampleRate = oversampledRate;
    oversampledSpec.maximumBlockSize = spec.maximumBlockSize * 2;
    oversampledSpec.numChannels = 2;
    filter.prepare (oversampledSpec);
    filter.reset();

    notchS1.fill (0.0f);
    notchS2.fill (0.0f);
    activeType = -1;

    const int latency = juce::roundToInt (oversampling.getLatencyInSamples());
    juce::dsp::ProcessSpec delaySpec = spec;
    delaySpec.numChannels = 2;
    dryDelay.prepare (delaySpec);
    dryDelay.setMaximumDelayInSamples (juce::jmax (1, latency + 1));
    dryDelay.setDelay (static_cast<float> (latency));
    dryDelay.reset();
    setLatencySamples (latency);

    dryBuffer.setSize (2, preparedSamples, false, false, true);

    mixSmooth.reset (spec.sampleRate, 0.02);
    gainSmooth.reset (spec.sampleRate, 0.02);
    bypassSmooth.reset (spec.sampleRate, 0.02);
    mixSmooth.setCurrentAndTargetValue (mixParam->load());
    gainSmooth.setCurrentAndTargetValue (gainParam->load());
    bypassSmooth.setCurrentAndTargetValue (bypassParam->load() > 0.5f ? 1.0f : 0.0f);
}

void PluginProcessor::updateNotchCoefficients (float cutoff, float resonance)
{
    const float nyquist = static_cast<float> (oversampledRate * 0.45);
    const float hz = juce::jlimit (20.0f, nyquist, cutoff);
    const float q = juce::jmax (0.1f, resonance);
    notchG = static_cast<float> (std::tan (juce::MathConstants<double>::pi * hz / oversampledRate));
    notchR2 = 1.0f / q;
    notchH = 1.0f / (1.0f + notchR2 * notchG + notchG * notchG);
}

float PluginProcessor::processNotchSample (int channel, float input) noexcept
{
    auto& s1 = notchS1[(size_t) channel];
    auto& s2 = notchS2[(size_t) channel];

    const float yHP = notchH * (input - s1 * (notchG + notchR2) - s2);
    const float yBP = yHP * notchG + s1;
    s1 = yHP * notchG + yBP;

    const float yLP = yBP * notchG + s2;
    s2 = yBP * notchG + yLP;

    return yLP + yHP;
}

void PluginProcessor::processAudio (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ignoreUnused (midi);

    const int numChannels = juce::jmin (buffer.getNumChannels(), 2);
    const int numSamples = juce::jmin (buffer.getNumSamples(), preparedSamples);

    const float cutoff = juce::jlimit (20.0f, 20000.0f, cutoffParam->load());
    const float resonance = juce::jlimit (0.1f, 10.0f, resonanceParam->load());
    const int filterType = juce::jlimit (0, 3, juce::roundToInt (filterTypeParam->load()));
    const int clipMode = juce::jlimit (0, 2, juce::roundToInt (clipModeParam->load()));
    const float drive = juce::jlimit (0.0f, 1.0f, driveParam->load());

    cutoffHz.store (cutoff, std::memory_order_relaxed);
    resonanceAmount.store (resonance, std::memory_order_relaxed);
    filterTypeIndex.store (static_cast<float> (filterType), std::memory_order_relaxed);

    float inPeak = 0.0f;

    for (int channel = 0; channel < numChannels; ++channel)
    {
        const auto* samples = buffer.getReadPointer (channel);

        for (int i = 0; i < numSamples; ++i)
            inPeak = juce::jmax (inPeak, std::abs (samples[i]));
    }

    inputPeak.store (inPeak, std::memory_order_relaxed);

    bypassSmooth.setTargetValue (bypassParam->load() > 0.5f ? 1.0f : 0.0f);

    if (bypassSmooth.getCurrentValue() >= 0.999f && bypassSmooth.getTargetValue() >= 0.999f)
    {
        bypassSmooth.skip (numSamples);
        outputPeak.store (inPeak, std::memory_order_relaxed);
        return;
    }

    for (int channel = 0; channel < numChannels; ++channel)
        dryBuffer.copyFrom (channel, 0, buffer, channel, 0, numSamples);

    juce::dsp::AudioBlock<float> block (buffer);
    block = block.getSubBlock (0, (size_t) numSamples);
    auto oversampled = oversampling.processSamplesUp (block);
    const float driveGain = 1.0f + drive * 8.0f;

    for (size_t channel = 0; channel < oversampled.getNumChannels(); ++channel)
    {
        auto* samples = oversampled.getChannelPointer (channel);

        for (size_t i = 0; i < oversampled.getNumSamples(); ++i)
            samples[i] = shapeSample (samples[i] * driveGain, clipMode);
    }

    if (filterType != activeType)
    {
        filter.reset();
        notchS1.fill (0.0f);
        notchS2.fill (0.0f);
        activeType = filterType;
    }

    if (filterType == 3)
    {
        updateNotchCoefficients (cutoff, resonance);

        for (int channel = 0; channel < numChannels; ++channel)
        {
            auto* samples = oversampled.getChannelPointer ((size_t) channel);

            for (size_t i = 0; i < oversampled.getNumSamples(); ++i)
                samples[i] = processNotchSample (channel, samples[i]);
        }
    }
    else
    {
        static constexpr std::array<juce::dsp::StateVariableTPTFilterType, 3> types {
            juce::dsp::StateVariableTPTFilterType::lowpass,
            juce::dsp::StateVariableTPTFilterType::bandpass,
            juce::dsp::StateVariableTPTFilterType::highpass
        };

        const float nyquist = static_cast<float> (oversampledRate * 0.45);
        filter.setCutoffFrequency (juce::jmin (cutoff, nyquist));
        filter.setResonance (resonance);
        filter.setType (types[(size_t) filterType]);

        juce::dsp::ProcessContextReplacing<float> context (oversampled);
        filter.process (context);
    }

    oversampling.processSamplesDown (block);

    mixSmooth.setTargetValue (juce::jlimit (0.0f, 1.0f, mixParam->load()));
    gainSmooth.setTargetValue (juce::jlimit (0.0f, 1.0f, gainParam->load()));

    float outPeak = 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        const float mix = mixSmooth.getNextValue();
        const float gain = gainSmooth.getNextValue();
        const float bypass = bypassSmooth.getNextValue();

        for (int channel = 0; channel < numChannels; ++channel)
        {
            const float dry = dryBuffer.getSample (channel, i);
            dryDelay.pushSample (channel, dry);
            const float delayed = dryDelay.popSample (channel);
            const float wet = buffer.getSample (channel, i);
            const float mixed = delayed * (1.0f - mix) + wet * mix;
            const float gained = mixed * gain;
            const float output = dry * bypass + gained * (1.0f - bypass);
            buffer.setSample (channel, i, output);
            outPeak = juce::jmax (outPeak, std::abs (output));
        }
    }

    outputPeak.store (outPeak, std::memory_order_relaxed);
}

juce::AudioProcessorEditor* PluginProcessor::createEditor()
{
    return vj::createEditorFromBinaryLayout (*this, apvts,
                                             BinaryData::layout_xml, BinaryData::layout_xmlSize,
                                             [this] (vj::VelocityEditor& editor)
                                             {
                                                 if (auto* button = dynamic_cast<juce::Button*> (
                                                         editor.getLayout().findComponentById ("inspectButton")))
                                                 {
                                                     button->onClick = [&editor]()
                                                     {
                                                         editor.getLayout().toggleInspector();
                                                     };
                                                 }

                                                 if (auto* curve = dynamic_cast<FilterCurveView*> (
                                                         editor.getLayout().findComponentById ("filterCurve")))
                                                     curve->setReadouts (&cutoffHz, &resonanceAmount, &filterTypeIndex);

                                                 if (auto* inputMeter = dynamic_cast<LevelMeterView*> (
                                                         editor.getLayout().findComponentById ("inputMeter")))
                                                     inputMeter->setPeakSource (&inputPeak);

                                                 if (auto* outputMeter = dynamic_cast<LevelMeterView*> (
                                                         editor.getLayout().findComponentById ("outputMeter")))
                                                     outputMeter->setPeakSource (&outputPeak);
                                             });
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PluginProcessor();
}
