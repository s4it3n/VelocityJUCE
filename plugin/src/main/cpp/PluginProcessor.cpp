#include "PluginProcessor.h"
#include "BinaryData.h"
#include <velocity/velocity.h>

//==============================================================================
PluginProcessor::PluginProcessor()
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
       apvts (*this, nullptr, "VelocityJUCERoot", {
           std::make_unique<juce::AudioParameterFloat>  (juce::ParameterID {"gain", 1}, "Gain", 0.0f, 1.0f, 0.8f),
           std::make_unique<juce::AudioParameterFloat>  (juce::ParameterID {"cutoff", 1}, "Cutoff", juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.3f), 1000.0f),
           std::make_unique<juce::AudioParameterFloat>  (juce::ParameterID {"resonance", 1}, "Resonance", 0.1f, 10.0f, 1.0f),
           std::make_unique<juce::AudioParameterBool>   (juce::ParameterID {"bypass", 1}, "Bypass", false),
           std::make_unique<juce::AudioParameterChoice> (juce::ParameterID {"filterType", 1}, "Filter Type", juce::StringArray {"Lowpass", "Highpass", "Bandpass"}, 0)
       })
{
}

PluginProcessor::~PluginProcessor()
{
}

//==============================================================================
const juce::String PluginProcessor::getName() const
{
    return JucePlugin_Name;
}

bool PluginProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool PluginProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool PluginProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double PluginProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int PluginProcessor::getNumPrograms()
{
    return 1;
}

int PluginProcessor::getCurrentProgram()
{
    return 0;
}

void PluginProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused (index);
}

const juce::String PluginProcessor::getProgramName (int index)
{
    juce::ignoreUnused (index);
    return {};
}

void PluginProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused (index, newName);
}

//==============================================================================
void PluginProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32> (samplesPerBlock);
    spec.numChannels = static_cast<juce::uint32> (juce::jmax (getTotalNumInputChannels(), getTotalNumOutputChannels()));

    filter.prepare (spec);
    filter.reset();
}

void PluginProcessor::releaseResources()
{
}

bool PluginProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}

void PluginProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                    juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    float currentGain = apvts.getRawParameterValue ("gain")->load();
    bool isBypassed = apvts.getRawParameterValue ("bypass")->load();
    float cutoff = apvts.getRawParameterValue ("cutoff")->load();
    float resonance = apvts.getRawParameterValue ("resonance")->load();
    const auto filterType = static_cast<int> (apvts.getRawParameterValue ("filterType")->load());

    if (isBypassed)
    {
        buffer.clear();
        return;
    }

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

//==============================================================================
bool PluginProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* PluginProcessor::createEditor()
{
    auto* editor = new vj::VelocityEditor (*this, apvts, BinaryData::layout_xml, BinaryData::layout_xmlSize);

    const auto wireUiCallbacks = [editor]()
    {
        if (auto* btn = dynamic_cast<juce::Button*> (editor->getLayout().findComponentById ("inspectButton")))
        {
            btn->onClick = [editor]()
            {
                editor->getLayout().toggleInspector();
            };
        }
    };

    wireUiCallbacks();
    editor->onLayoutReloaded = wireUiCallbacks;

    return editor;
}

//==============================================================================
void PluginProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void PluginProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr)
    {
        if (xmlState->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
    }
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PluginProcessor();
}
