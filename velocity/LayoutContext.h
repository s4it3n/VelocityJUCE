#pragma once

#include "AttachmentPool.h"
#include <juce_audio_processors/juce_audio_processors.h>

namespace vj
{
    class VelocityLookAndFeel;

    struct LayoutContext
    {
        juce::AudioProcessorValueTreeState& apvts;
        AttachmentPool& attachments;
        VelocityLookAndFeel* lookAndFeel = nullptr;
        bool useFlexLayout = false;
        /** Standalone Debug (and unit tests): show debugOnly chrome. Hosts never do. */
        bool includeDebugChrome = false;
    };
}
