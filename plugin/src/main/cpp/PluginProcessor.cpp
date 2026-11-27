#include "PluginProcessor.h"
#include "BinaryData.h"

PluginProcessor::PluginProcessor()
    : vj::VelocityProcessor ({
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "gain", 1 }, "Gain", 0.0f, 1.0f, 0.8f),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "cutoff", 1 }, "Cutoff",
              juce::NormalisableRange<float> (20.0f, 20000.0f, 1.0f, 0.3f), 1000.0f),
          std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { "resonance", 1 }, "Resonance", 0.1f, 10.0f, 1.0f),
          std::make_unique<juce::AudioParameterBool> (juce::ParameterID { "bypass", 1 }, "Bypass", false),
          std::make_unique<juce::AudioParameterChoice> (juce::ParameterID { "filterType", 1 }, "Filter Type",
              juce::StringArray { "Lowpass", "Highpass", "Bandpass" }, 0)
      })
{
}

void PluginProcessor::prepare (const juce::dsp::ProcessSpec& spec)
{
    filter.prepare (spec);
    filter.reset();
}

void PluginProcessor::processAudio (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ignoreUnused (midi);

    const float currentGain = apvts.getRawParameterValue ("gain")->load();
    const bool isBypassed = apvts.getRawParameterValue ("bypass")->load() > 0.5f;
    const float cutoff = apvts.getRawParameterValue ("cutoff")->load();
    const float resonance = apvts.getRawParameterValue ("resonance")->load();
    const auto filterType = static_cast<int> (apvts.getRawParameterValue ("filterType")->load());

    if (isBypassed)
        return;

    filter.setCutoffFrequency (cutoff);
    filter.setResonance (resonance);

    static constexpr std::array filterTypes {
        juce::dsp::StateVariableTPTFilterType::lowpass,
        juce::dsp::StateVariableTPTFilterType::highpass,
        juce::dsp::StateVariableTPTFilterType::bandpass,
    };

    filter.setType (filterTypes[static_cast<size_t> (juce::jlimit (0, 2, filterType))]);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    filter.process (context);
    buffer.applyGain (currentGain);
}

juce::AudioProcessorEditor* PluginProcessor::createEditor()
{
    return vj::createEditorFromBinaryLayout (*this, apvts,
                                             BinaryData::layout_xml, BinaryData::layout_xmlSize,
                                             [] (vj::VelocityEditor& editor)
                                             {
                                                 if (auto* btn = dynamic_cast<juce::Button*> (
                                                         editor.getLayout().findComponentById ("inspectButton")))
                                                 {
                                                     btn->onClick = [&editor]()
                                                     {
                                                         editor.getLayout().toggleInspector();
                                                     };
                                                 }
                                             });
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PluginProcessor();
}
