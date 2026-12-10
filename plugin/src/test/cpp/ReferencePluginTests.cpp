#include <PluginProcessor.h>
#include <BinaryData.h>
#include <velocity/velocity.h>
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include <cmath>

namespace
{
    void setParameter (PluginProcessor& plugin, const char* id, float value)
    {
        auto* parameter = plugin.apvts.getParameter (id);
        REQUIRE (parameter != nullptr);
        parameter->setValueNotifyingHost (parameter->convertTo0to1 (value));
    }

    bool bufferIsFinite (const juce::AudioBuffer<float>& buffer)
    {
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
            for (int i = 0; i < buffer.getNumSamples(); ++i)
                if (! std::isfinite (buffer.getSample (channel, i)))
                    return false;

        return true;
    }
}

TEST_CASE ("Reference layout parses and binds parameters", "[plugin]")
{
    juce::ScopedJuceInitialiser_GUI gui;
    juce::ignoreUnused (gui);

    PluginProcessor plugin;
    juce::Component parent;
    vj::VelocityLayout layout (parent, plugin.apvts);

    const juce::String xml = juce::String::createStringFromData (BinaryData::layout_xml,
                                                                  BinaryData::layout_xmlSize);

    REQUIRE (layout.loadFromString (xml));
    REQUIRE (layout.getLastError().isEmpty());
    REQUIRE (parent.getWidth() == 960);
    REQUIRE (parent.getHeight() == 600);

    for (const char* id : { "filterCurve", "inputMeter", "outputMeter", "filterTypeBox",
                            "clipModeBox", "driveKnob", "cutoffKnob", "resonanceKnob",
                            "mixKnob", "gainKnob", "bypassButton" })
        REQUIRE (layout.findComponentById (id) != nullptr);

    // Programmer bar lives in VelocityEditor (Standalone Debug), not layout.xml
    REQUIRE (layout.findComponentById ("inspectButton") == nullptr);
    REQUIRE (layout.findComponentById ("statusBadge") == nullptr);

    for (const char* id : { "drive", "clipMode", "cutoff", "resonance", "filterType", "mix", "gain", "bypass" })
        REQUIRE (plugin.apvts.getParameter (id) != nullptr);
}

TEST_CASE ("Reference state round-trips through XML", "[plugin]")
{
    juce::ScopedJuceInitialiser_GUI gui;
    juce::ignoreUnused (gui);

    PluginProcessor plugin;
    setParameter (plugin, "cutoff", 2500.0f);
    setParameter (plugin, "drive", 0.4f);
    setParameter (plugin, "clipMode", 2.0f);
    setParameter (plugin, "filterType", 3.0f);
    setParameter (plugin, "bypass", 1.0f);

    juce::MemoryBlock state;
    plugin.getStateInformation (state);

    PluginProcessor restored;
    restored.setStateInformation (state.getData(), (int) state.getSize());

    REQUIRE (restored.apvts.getRawParameterValue ("cutoff")->load() == Catch::Approx (2500.0f).margin (1.0f));
    REQUIRE (restored.apvts.getRawParameterValue ("drive")->load() == Catch::Approx (0.4f).margin (0.001f));
    REQUIRE (restored.apvts.getRawParameterValue ("clipMode")->load() == Catch::Approx (2.0f).margin (0.001f));
    REQUIRE (restored.apvts.getRawParameterValue ("filterType")->load() == Catch::Approx (3.0f).margin (0.001f));
    REQUIRE (restored.apvts.getRawParameterValue ("bypass")->load() == Catch::Approx (1.0f).margin (0.001f));
}

TEST_CASE ("Reference silence in stays silence out", "[plugin]")
{
    juce::ScopedJuceInitialiser_GUI gui;
    juce::ignoreUnused (gui);

    PluginProcessor plugin;
    plugin.prepareToPlay (48000.0, 128);

    juce::AudioBuffer<float> buffer (2, 128);
    buffer.clear();
    juce::MidiBuffer midi;
    plugin.processBlock (buffer, midi);

    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        for (int i = 0; i < buffer.getNumSamples(); ++i)
            REQUIRE (buffer.getSample (channel, i) == Catch::Approx (0.0f).margin (1.0e-4f));
}

TEST_CASE ("Reference bypass matches the input", "[plugin]")
{
    juce::ScopedJuceInitialiser_GUI gui;
    juce::ignoreUnused (gui);

    PluginProcessor plugin;
    setParameter (plugin, "bypass", 1.0f);
    setParameter (plugin, "drive", 1.0f);
    setParameter (plugin, "resonance", 10.0f);
    plugin.prepareToPlay (48000.0, 128);

    juce::AudioBuffer<float> buffer (2, 128);

    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        const float sample = std::sin (0.2f * (float) i);
        buffer.setSample (0, i, sample);
        buffer.setSample (1, i, -0.5f * sample);
    }

    juce::AudioBuffer<float> expected;
    expected.makeCopyOf (buffer);

    juce::MidiBuffer midi;
    plugin.processBlock (buffer, midi);

    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        for (int i = 0; i < buffer.getNumSamples(); ++i)
            REQUIRE (buffer.getSample (channel, i) == Catch::Approx (expected.getSample (channel, i)).margin (1.0e-6f));
}

TEST_CASE ("Reference extreme drive and resonance stay finite", "[plugin]")
{
    juce::ScopedJuceInitialiser_GUI gui;
    juce::ignoreUnused (gui);

    PluginProcessor plugin;
    setParameter (plugin, "drive", 1.0f);
    setParameter (plugin, "mix", 1.0f);
    setParameter (plugin, "gain", 1.0f);
    plugin.prepareToPlay (48000.0, 128);

    juce::AudioBuffer<float> buffer (2, 128);
    juce::MidiBuffer midi;

    for (int clipMode = 0; clipMode < 3; ++clipMode)
    {
        setParameter (plugin, "clipMode", (float) clipMode);

        for (int filterType = 0; filterType < 4; ++filterType)
        {
            setParameter (plugin, "filterType", (float) filterType);

            for (float resonance : { 0.1f, 1.0f, 10.0f })
            {
                setParameter (plugin, "resonance", resonance);
                setParameter (plugin, "cutoff", filterType == 2 ? 80.0f : 8000.0f);

                float phase = 0.0f;

                for (int block = 0; block < 4; ++block)
                {
                    for (int i = 0; i < buffer.getNumSamples(); ++i)
                    {
                        const float sample = 0.95f * std::sin (phase);
                        phase += 0.07f;
                        buffer.setSample (0, i, sample);
                        buffer.setSample (1, i, sample * 0.8f);
                    }

                    plugin.processBlock (buffer, midi);
                    REQUIRE (bufferIsFinite (buffer));
                }
            }
        }
    }
}
