#pragma once

#include "VelocityComponent.h"

namespace vj {

    class ComboBoxComponent : public VelocityComponent
    {
    public:
        ComboBoxComponent() = default;
        ~ComboBoxComponent() override = default;

        void parse (const juce::XmlElement* element,
                    juce::AudioProcessorValueTreeState& vts,
                    juce::Component& parent) override
        {
            auto bounds = XmlHelpers::parseBounds (element, { 0, 0, 120, 25 });
            comboBox.setBounds (bounds);

            if (element->hasAttribute ("options"))
            {
                juce::StringArray options;
                options.addTokens (element->getStringAttribute ("options"), ",", "\"");

                int itemId = 1;
                for (auto& option : options)
                {
                    comboBox.addItem (option.trim(), itemId++);
                }
            }

            if (element->hasAttribute ("id"))
                comboBox.setComponentID (element->getStringAttribute ("id"));

            if (element->hasAttribute ("parameterId"))
            {
                attachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
                    vts, element->getStringAttribute ("parameterId"), comboBox);
            }

            parent.addAndMakeVisible (comboBox);
        }

        juce::Component* getJuceComponent() override { return &comboBox; }

    private:
        juce::ComboBox comboBox;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> attachment;
    };

}
