#pragma once

#include "VelocityComponent.h"

namespace vj {

    class KnobComponent : public VelocityComponent
    {
    public:
        KnobComponent() = default;
        ~KnobComponent() override = default;

        void parse (const juce::XmlElement* element,
                    juce::AudioProcessorValueTreeState& vts,
                    juce::Component& parent) override
        {
            auto bounds = XmlHelpers::parseBounds (element, { 0, 0, 80, 80 });

            juce::String styleStr = element->getStringAttribute ("style", "rotary").toLowerCase();
            if (styleStr == "linear_h" || styleStr == "linearhorizontal")
                slider.setSliderStyle (juce::Slider::LinearHorizontal);
            else if (styleStr == "linear_v" || styleStr == "linearvertical")
                slider.setSliderStyle (juce::Slider::LinearVertical);
            else
                slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);

            bool showTextBox = element->getBoolAttribute ("textBox", false);
            if (showTextBox)
                slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
            else
                slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);

            if (element->hasAttribute ("label"))
            {
                juce::String labelText = element->getStringAttribute ("label");
                label.setText (labelText, juce::dontSendNotification);
                label.setJustificationType (juce::Justification::centred);

                int labelHeight = 20;
                label.setBounds (bounds.getX(), bounds.getY(), bounds.getWidth(), labelHeight);
                slider.setBounds (bounds.getX(), bounds.getY() + labelHeight, bounds.getWidth(), juce::jmax (10, bounds.getHeight() - labelHeight));

                parent.addAndMakeVisible (label);
            }
            else
            {
                slider.setBounds (bounds);
            }

            if (element->hasAttribute ("parameterId"))
            {
                attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                    vts, element->getStringAttribute ("parameterId"), slider);
            }

            if (element->hasAttribute ("id"))
                slider.setComponentID (element->getStringAttribute ("id"));

            parent.addAndMakeVisible (slider);
        }

        juce::Component* getJuceComponent() override { return &slider; }

    private:
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

}
