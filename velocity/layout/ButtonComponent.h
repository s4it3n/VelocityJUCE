#pragma once

#include "VelocityComponent.h"
#include "../LayoutContext.h"
#include <memory>

namespace vj
{

    class ButtonComponent final : public VelocityComponent
    {
    public:
        ButtonComponent() = default;
        ~ButtonComponent() override = default;

        void parse (const juce::XmlElement* element,
                    LayoutContext& context,
                    juce::Component& parent) override
        {
            const bool isToggleTag = element->getTagName().equalsIgnoreCase ("ToggleButton");

            if (isToggleTag)
                button = std::make_unique<juce::ToggleButton>();
            else
                button = std::make_unique<juce::TextButton>();

            if (! context.useFlexLayout)
                button->setBounds (XmlHelpers::parseBounds (element, { 0, 0, 100, 30 }));

            if (element->hasAttribute ("text"))
                button->setButtonText (element->getStringAttribute ("text"));

            if (element->hasAttribute ("id"))
                button->setComponentID (element->getStringAttribute ("id"));

            // TextButton can optionally latch; ToggleButton always toggles.
            if (! isToggleTag)
                button->setClickingTogglesState (element->getBoolAttribute ("toggle", false));

            if (element->hasAttribute ("parameterId"))
                context.attachments.attachButton (context.apvts,
                                                  element->getStringAttribute ("parameterId"),
                                                  *button);

            parent.addAndMakeVisible (*button);
        }

        juce::Component* getJuceComponent() override { return button.get(); }

    private:
        std::unique_ptr<juce::Button> button;
    };

}
