#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "VelocityEditor.h"

namespace vj
{

    /** JUCE AudioProcessor with the usual plugin boilerplate filled in.
        Override prepare() and processAudio(); override any JUCE method as usual. */
    class VelocityProcessor : public juce::AudioProcessor
    {
    public:
        using ParameterLayout = juce::AudioProcessorValueTreeState::ParameterLayout;

        static BusesProperties defaultStereoEffectBuses()
        {
            return BusesProperties()
               #if ! JucePlugin_IsMidiEffect
                #if ! JucePlugin_IsSynth
                 .withInput ("Input", juce::AudioChannelSet::stereo(), true)
                #endif
                 .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
               #endif
                ;
        }

        explicit VelocityProcessor (ParameterLayout parameters,
                                    BusesProperties buses = defaultStereoEffectBuses())
            : juce::AudioProcessor (std::move (buses)),
              apvts (*this, nullptr, "VelocityJUCERoot", std::move (parameters))
        {
        }

        const juce::String getName() const override { return JucePlugin_Name; }

        bool acceptsMidi() const override
        {
           #if JucePlugin_WantsMidiInput
            return true;
           #else
            return false;
           #endif
        }

        bool producesMidi() const override
        {
           #if JucePlugin_ProducesMidiOutput
            return true;
           #else
            return false;
           #endif
        }

        bool isMidiEffect() const override
        {
           #if JucePlugin_IsMidiEffect
            return true;
           #else
            return false;
           #endif
        }

        double getTailLengthSeconds() const override { return 0.0; }

        int getNumPrograms() override { return 1; }
        int getCurrentProgram() override { return 0; }
        void setCurrentProgram (int) override {}
        const juce::String getProgramName (int) override { return {}; }
        void changeProgramName (int, const juce::String&) override {}

        bool hasEditor() const override { return true; }

        juce::AudioProcessorEditor* createEditor() override
        {
            return new VelocityEditor (*this, apvts, nullptr, 0);
        }

        bool isBusesLayoutSupported (const BusesLayout& layouts) const override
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

        void prepareToPlay (double sampleRate, int samplesPerBlock) override
        {
            juce::dsp::ProcessSpec spec;
            spec.sampleRate = sampleRate;
            spec.maximumBlockSize = static_cast<juce::uint32> (samplesPerBlock);
            spec.numChannels = static_cast<juce::uint32> (
                juce::jmax (getTotalNumInputChannels(), getTotalNumOutputChannels()));
            prepare (spec);
        }

        void releaseResources() override { release(); }

        void processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) override
        {
            juce::ScopedNoDenormals noDenormals;

            for (auto i = getTotalNumInputChannels(); i < getTotalNumOutputChannels(); ++i)
                buffer.clear (i, 0, buffer.getNumSamples());

            processAudio (buffer, midi);
        }

        void getStateInformation (juce::MemoryBlock& destData) override
        {
            if (auto xml = apvts.copyState().createXml())
                copyXmlToBinary (*xml, destData);
        }

        void setStateInformation (const void* data, int sizeInBytes) override
        {
            if (auto xml = getXmlFromBinary (data, sizeInBytes))
                if (xml->hasTagName (apvts.state.getType()))
                    apvts.replaceState (juce::ValueTree::fromXml (*xml));
        }

        juce::AudioProcessorValueTreeState apvts;

    protected:
        virtual void prepare (const juce::dsp::ProcessSpec&) {}
        virtual void release() {}
        virtual void processAudio (juce::AudioBuffer<float>&, juce::MidiBuffer&) = 0;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VelocityProcessor)
    };

    /** One-liner editor using BinaryData layout.xml. */
    inline juce::AudioProcessorEditor* createEditorFromBinaryLayout (
        juce::AudioProcessor& processor,
        juce::AudioProcessorValueTreeState& apvts,
        const char* xmlData,
        int xmlSize,
        std::function<void (VelocityEditor&)> wireUi = nullptr)
    {
        auto* editor = new VelocityEditor (processor, apvts, xmlData, xmlSize);

        if (wireUi)
        {
            wireUi (*editor);
            editor->onLayoutReloaded = [editor, wireUi]() { wireUi (*editor); };
        }

        return editor;
    }

}
