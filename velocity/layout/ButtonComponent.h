#pragma once

#include "VelocityComponent.h"

namespace vj {

    class ButtonComponent : public VelocityComponent
    {
    public:
        ButtonComponent() = default;
        ~ButtonComponent() override = default;

        void parse (const juce::XmlElement* element,
                    juce::AudioProcessorValueTreeState& vts,
                    juce::Component& parent) override
        {
            auto bounds = XmlHelpers::parseBounds (element, { 0, 0, 100, 30 });
            button.setBounds (bounds);

            if (element->hasAttribute ("text"))
                button.setButtonText (element->getStringAttribute ("text"));

            if (element->hasAttribute ("id"))
                button.setComponentID (element->getStringAttribute ("id"));

            bool isToggle = element->getBoolAttribute ("toggle", false);
            button.setClickingTogglesState (isToggle);

            if (element->hasAttribute ("parameterId"))
            {
                attachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                    vts, element->getStringAttribute ("parameterId"), button);
            }

            parent.addAndMakeVisible (button);
        }

        juce::Component* getJuceComponent() override { return &button; }

    private:
        juce::TextButton button;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> attachment;
    };

}
