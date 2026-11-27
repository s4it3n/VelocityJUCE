#pragma once

#include <velocity/velocity.h>
#include <juce_dsp/juce_dsp.h>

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

private:
    void prepare (const juce::dsp::ProcessSpec& spec) override;
    void processAudio (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) override;

    juce::dsp::StateVariableTPTFilter<float> filter;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginProcessor)
};
