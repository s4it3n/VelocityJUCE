#include <velocity/velocity.h>

/** Custom XML tag wrapping a raw juce::Slider.
 *  Bounds, id, and parameterId are filled in by vj::Widget.
 *
 *  XML: <LevelMeter parameterId="gain" id="outputMeter" width="24" height="140" />
 */
class LevelMeter final : public vj::Widget<juce::Slider>
{
protected:
    juce::Rectangle<int> defaultBounds() const override { return { 0, 0, 24, 140 }; }

    void setup (const juce::XmlElement&, vj::LayoutContext&) override
    {
        view.setSliderStyle (juce::Slider::LinearBarVertical);
        view.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        view.setColour (juce::Slider::trackColourId, juce::Colour (0xFF3574F0));
        view.setColour (juce::Slider::backgroundColourId, juce::Colour (0xFF18191B));
    }
};

VELOCITY_COMPONENT (LevelMeter, "LevelMeter")
