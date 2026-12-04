#pragma once
#include <PluginProcessor.h>
#include <memory>

[[maybe_unused]] static void runWithinPluginEditor (const std::function<void (PluginProcessor& plugin)>& testCode)
{
    PluginProcessor plugin;
    const auto editor = std::unique_ptr<juce::AudioProcessorEditor> (plugin.createEditor());

    testCode (plugin);
    juce::ignoreUnused (editor);
}
