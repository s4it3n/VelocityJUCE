#pragma once

#include "VelocityComponent.h"
#include "../ComponentFactory.h"

namespace vj {

    class PanelComponent : public VelocityComponent, public juce::Component
    {
    public:
        PanelComponent() = default;
        ~PanelComponent() override = default;

        void parse (const juce::XmlElement* element,
                    juce::AudioProcessorValueTreeState& vts,
                    juce::Component& parent) override
        {
            auto bounds = XmlHelpers::parseBounds (element, { 0, 0, 200, 200 });
            setBounds (bounds);

            if (element->hasAttribute ("background"))
                bgColor = XmlHelpers::parseColour (element->getStringAttribute ("background"), juce::Colour (0xFF252528));

            if (element->hasAttribute ("border"))
                borderColor = XmlHelpers::parseColour (element->getStringAttribute ("border"), juce::Colours::grey);

            if (element->hasAttribute ("title"))
                titleText = element->getStringAttribute ("title");

            if (element->hasAttribute ("id"))
                setComponentID (element->getStringAttribute ("id"));

            children.clear();
            for (auto* childElement : element->getChildIterator())
            {
                auto tagName = childElement->getTagName();
                auto childComp = ComponentFactory::getInstance().createComponent (tagName);

                if (childComp != nullptr)
                {
                    childComp->parse (childElement, vts, *this);
                    children.add (childComp.release());
                }
                else
                {
                    juce::Logger::writeToLog ("Velocity Error: Unknown tag <" + tagName + "> inside Panel");
                }
            }

            parent.addAndMakeVisible (*this);
        }

        juce::Component* getJuceComponent() override { return this; }

        void paint (juce::Graphics& g) override
        {
            auto bounds = getLocalBounds().toFloat();

            g.setColour (bgColor);
            g.fillRoundedRectangle (bounds, 8.0f);

            if (borderColor != juce::Colours::transparentBlack)
            {
                g.setColour (borderColor);
                g.drawRoundedRectangle (bounds.reduced (0.5f), 8.0f, 1.5f);
            }

            if (titleText.isNotEmpty())
            {
                g.setColour (juce::Colours::white.withAlpha (0.9f));
                g.setFont (juce::FontOptions (14.0f));
                g.drawText (titleText, getLocalBounds().removeFromTop (26).reduced (10, 0), juce::Justification::left, true);
            }
        }

    private:
        juce::Colour bgColor { juce::Colour (0xFF252528) };
        juce::Colour borderColor { juce::Colours::transparentBlack };
        juce::String titleText;
        juce::OwnedArray<VelocityComponent> children;
    };

}
