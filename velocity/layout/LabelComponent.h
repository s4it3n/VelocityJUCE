#pragma once

#include "VelocityComponent.h"
#include "../LayoutContext.h"
#include "../theme/VelocityLookAndFeel.h"

namespace vj
{

    class LabelComponent final : public VelocityComponent
    {
    public:
        LabelComponent() = default;
        ~LabelComponent() override = default;

        void parse (const juce::XmlElement* element,
                    LayoutContext& context,
                    juce::Component& parent) override
        {
            if (! context.useFlexLayout)
                label.setBounds (XmlHelpers::parseBounds (element, { 0, 0, 120, 24 }));

            if (element->hasAttribute ("text"))
                label.setText (element->getStringAttribute ("text"), juce::dontSendNotification);

            const float fontSize = (float) element->getDoubleAttribute ("fontSize", 14.0);
            label.setFont (juce::FontOptions (fontSize));

            const juce::String alignStr = element->getStringAttribute ("align", "center").toLowerCase();
            if (alignStr == "left")
                label.setJustificationType (juce::Justification::left);
            else if (alignStr == "right")
                label.setJustificationType (juce::Justification::right);
            else
                label.setJustificationType (juce::Justification::centred);

            juce::Colour textColour = context.lookAndFeel != nullptr
                ? context.lookAndFeel->getThemeConfig().text
                : ThemeConfig{}.text;

            if (element->hasAttribute ("color"))
                textColour = XmlHelpers::parseColour (element->getStringAttribute ("color"), textColour);

            label.setColour (juce::Label::textColourId, textColour);

            if (element->hasAttribute ("id"))
                label.setComponentID (element->getStringAttribute ("id"));

            parent.addAndMakeVisible (label);
        }

        juce::Component* getJuceComponent() override { return &label; }

    private:
        juce::Label label;
    };

}
