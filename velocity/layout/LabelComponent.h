#pragma once

#include "VelocityComponent.h"

namespace vj {

    class LabelComponent : public VelocityComponent
    {
    public:
        LabelComponent() = default;
        ~LabelComponent() override = default;

        void parse (const juce::XmlElement* element,
                    juce::AudioProcessorValueTreeState& vts,
                    juce::Component& parent) override
        {
            juce::ignoreUnused (vts);

            auto bounds = XmlHelpers::parseBounds (element, { 0, 0, 120, 24 });
            label.setBounds (bounds);

            if (element->hasAttribute ("text"))
                label.setText (element->getStringAttribute ("text"), juce::dontSendNotification);

            float fontSize = (float) element->getDoubleAttribute ("fontSize", 14.0);
            label.setFont (juce::FontOptions (fontSize));

            juce::String alignStr = element->getStringAttribute ("align", "center").toLowerCase();
            if (alignStr == "left")
                label.setJustificationType (juce::Justification::left);
            else if (alignStr == "right")
                label.setJustificationType (juce::Justification::right);
            else
                label.setJustificationType (juce::Justification::centred);

            if (element->hasAttribute ("color"))
            {
                auto color = XmlHelpers::parseColour (element->getStringAttribute ("color"));
                label.setColour (juce::Label::textColourId, color);
            }

            if (element->hasAttribute ("id"))
                label.setComponentID (element->getStringAttribute ("id"));

            parent.addAndMakeVisible (label);
        }

        juce::Component* getJuceComponent() override { return &label; }

    private:
        juce::Label label;
    };

}
