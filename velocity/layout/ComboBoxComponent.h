#pragma once

#include "VelocityComponent.h"
#include "../LayoutContext.h"

namespace vj
{

    class ComboBoxComponent final : public VelocityComponent
    {
    public:
        ComboBoxComponent() = default;
        ~ComboBoxComponent() override = default;

        void parse (const juce::XmlElement* element,
                    LayoutContext& context,
                    juce::Component& parent) override
        {
            if (! context.useFlexLayout)
                comboBox.setBounds (XmlHelpers::parseBounds (element, { 0, 0, 120, 25 }));

            if (element->hasAttribute ("options"))
            {
                juce::StringArray options;
                options.addTokens (element->getStringAttribute ("options"), ",", "\"");

                int itemId = 1;
                for (auto& option : options)
                    comboBox.addItem (option.trim(), itemId++);
            }

            if (element->hasAttribute ("id"))
                comboBox.setComponentID (element->getStringAttribute ("id"));

            if (element->hasAttribute ("parameterId"))
                context.attachments.attachComboBox (context.apvts, element->getStringAttribute ("parameterId"), comboBox);

            parent.addAndMakeVisible (comboBox);
        }

        juce::Component* getJuceComponent() override { return &comboBox; }

    private:
        juce::ComboBox comboBox;
    };

}
