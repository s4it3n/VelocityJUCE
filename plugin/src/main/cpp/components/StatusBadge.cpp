#include <velocity/velocity.h>

class StatusBadgeView final : public juce::Component
{
public:
    juce::String text;
    juce::Colour accent { 0xFF57965C };

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();

        g.setColour (accent.withAlpha (0.18f));
        g.fillRoundedRectangle (bounds, 4.0f);

        g.setColour (accent);
        g.drawRoundedRectangle (bounds.reduced (0.5f), 4.0f, 1.0f);

        g.setColour (accent.brighter (0.35f));
        g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
        g.drawText (text, getLocalBounds(), juce::Justification::centred, true);
    }
};

/** Example custom component. Copy this file; CMake picks it up automatically.
 *  XML: <StatusBadge text="READY" color="57965c" id="statusBadge" />
 */
class StatusBadge final : public vj::Widget<StatusBadgeView>
{
protected:
    juce::Rectangle<int> defaultBounds() const override { return { 0, 0, 80, 24 }; }

    void setup (const juce::XmlElement& element, vj::LayoutContext&) override
    {
        if (element.hasAttribute ("text"))
            view.text = element.getStringAttribute ("text");

        if (element.hasAttribute ("color"))
            view.accent = vj::XmlHelpers::parseColour (element.getStringAttribute ("color"), view.accent);
    }
};

VELOCITY_COMPONENT (StatusBadge, "StatusBadge")
