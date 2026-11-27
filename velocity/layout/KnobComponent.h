#pragma once

#include "VelocityComponent.h"
#include "../LayoutContext.h"

namespace vj
{

    class KnobComponent final : public VelocityComponent
    {
    public:
        KnobComponent() = default;
        ~KnobComponent() override = default;

        void parse (const juce::XmlElement* element,
                    LayoutContext& context,
                    juce::Component& parent) override
        {
            if (! context.useFlexLayout)
                container.setBounds (XmlHelpers::parseBounds (element, { 0, 0, 80, 80 }));

            juce::String styleStr = element->getStringAttribute ("style", "rotary").toLowerCase();
            if (styleStr == "linear_h" || styleStr == "linearhorizontal")
                slider.setSliderStyle (juce::Slider::LinearHorizontal);
            else if (styleStr == "linear_v" || styleStr == "linearvertical")
                slider.setSliderStyle (juce::Slider::LinearVertical);
            else
                slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);

            const bool showTextBox = element->getBoolAttribute ("textBox", false);
            if (showTextBox)
                slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
            else
                slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);

            container.slider = &slider;
            container.hasLabel = element->hasAttribute ("label");

            if (container.hasLabel)
            {
                label.setText (element->getStringAttribute ("label"), juce::dontSendNotification);
                label.setJustificationType (juce::Justification::centred);
                container.label = &label;
                container.addAndMakeVisible (label);
            }

            if (element->hasAttribute ("parameterId"))
                context.attachments.attachSlider (context.apvts, element->getStringAttribute ("parameterId"), slider);

            if (element->hasAttribute ("id"))
                slider.setComponentID (element->getStringAttribute ("id"));

            container.addAndMakeVisible (slider);
            container.layoutChildren();
            parent.addAndMakeVisible (container);
        }

        juce::Component* getJuceComponent() override { return &container; }

    private:
        class KnobContainer final : public juce::Component
        {
        public:
            juce::Slider* slider = nullptr;
            juce::Label* label = nullptr;
            bool hasLabel = false;

            void resized() override { layoutChildren(); }

            void layoutChildren()
            {
                if (slider == nullptr)
                    return;

                auto bounds = getLocalBounds();

                if (hasLabel && label != nullptr)
                {
                    constexpr int labelHeight = 20;
                    label->setBounds (0, 0, bounds.getWidth(), labelHeight);
                    slider->setBounds (0, labelHeight, bounds.getWidth(), juce::jmax (10, bounds.getHeight() - labelHeight));
                }
                else
                {
                    slider->setBounds (bounds);
                }
            }
        };

        KnobContainer container;
        juce::Slider slider;
        juce::Label label;
    };

}
