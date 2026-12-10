#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../LayoutContext.h"

namespace vj {

    class VelocityComponent
    {
    public:
        virtual ~VelocityComponent() = default;

        virtual void parse (const juce::XmlElement* element,
                            LayoutContext& context,
                            juce::Component& parent) = 0;

        virtual juce::Component* getJuceComponent() = 0;
    };

    struct XmlHelpers
    {
        static juce::Colour parseColour (const juce::String& colorStr, juce::Colour defaultColor = juce::Colours::transparentBlack)
        {
            if (colorStr.isEmpty())
                return defaultColor;

            auto cleanStr = colorStr.trim();
            if (cleanStr.startsWith ("#"))
                cleanStr = cleanStr.substring (1);

            if (cleanStr.length() == 6)
                return juce::Colour::fromString ("ff" + cleanStr);
            if (cleanStr.length() == 8)
                return juce::Colour::fromString (cleanStr);

            return defaultColor;
        }

        static juce::Rectangle<int> parseBounds (const juce::XmlElement* element, juce::Rectangle<int> defaultBounds = {})
        {
            int x = element->getIntAttribute ("x", defaultBounds.getX());
            int y = element->getIntAttribute ("y", defaultBounds.getY());
            int w = element->getIntAttribute ("width", defaultBounds.getWidth());
            int h = element->getIntAttribute ("height", defaultBounds.getHeight());

            return { x, y, w, h };
        }

        /** True when the element is marked debugOnly="true". */
        static bool isDebugOnly (const juce::XmlElement& element)
        {
            return element.getBoolAttribute ("debugOnly", false)
                || element.getStringAttribute ("debugOnly").equalsIgnoreCase ("true");
        }

        /** Skip debugOnly nodes unless includeDebugChrome is set (Standalone Debug). */
        static bool shouldInclude (const juce::XmlElement& element, bool includeDebugChrome)
        {
            return ! isDebugOnly (element) || includeDebugChrome;
        }
    };

}
