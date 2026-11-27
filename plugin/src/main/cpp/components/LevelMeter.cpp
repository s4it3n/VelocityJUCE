#include <velocity/velocity.h>

/** Escape hatch example: wrap any JUCE widget as an XML tag.
 *
 *  Built-in XML has Knob/Slider, but this shows how to drop in a raw
 *  juce::Slider (linear bar) when you need a JUCE control Velocity does
 *  not ship yet. Full JUCE APIs are legal here.
 *
 *  XML:
 *    <LevelMeter parameterId="gain" id="outputMeter" width="24" height="140" />
 */
class LevelMeter final : public vj::VelocityComponent
{
public:
    void parse (const juce::XmlElement* element,
                vj::LayoutContext& context,
                juce::Component& parent) override
    {
        slider.setSliderStyle (juce::Slider::LinearBarVertical);
        slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        slider.setColour (juce::Slider::trackColourId, juce::Colour (0xFF3574F0));
        slider.setColour (juce::Slider::backgroundColourId, juce::Colour (0xFF18191B));

        if (! context.useFlexLayout)
            slider.setBounds (vj::XmlHelpers::parseBounds (element, { 0, 0, 24, 140 }));
        else
            slider.setSize (element->getIntAttribute ("width", 24),
                            element->getIntAttribute ("height", 140));

        if (element->hasAttribute ("id"))
            slider.setComponentID (element->getStringAttribute ("id"));

        if (element->hasAttribute ("parameterId"))
            context.attachments.attachSlider (context.apvts,
                                              element->getStringAttribute ("parameterId"),
                                              slider);

        parent.addAndMakeVisible (slider);
    }

    juce::Component* getJuceComponent() override { return &slider; }

private:
    juce::Slider slider;
};

VELOCITY_COMPONENT (LevelMeter, "LevelMeter")
