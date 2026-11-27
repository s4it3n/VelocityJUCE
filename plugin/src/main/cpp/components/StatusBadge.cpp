#include <velocity/velocity.h>

/** Example custom component — copy this file to create your own.
 *
 *  XML usage:
 *    <StatusBadge text="READY" color="57965c" x="10" y="10" width="80" height="24" />
 */
class StatusBadge final : public vj::VelocityComponent
{
public:
    void parse (const juce::XmlElement* element,
                vj::LayoutContext& context,
                juce::Component& parent) override
    {
        juce::ignoreUnused (context);

        if (! context.useFlexLayout)
            badge.setBounds (vj::XmlHelpers::parseBounds (element, { 0, 0, 80, 24 }));

        if (element->hasAttribute ("text"))
            badge.text = element->getStringAttribute ("text");

        if (element->hasAttribute ("color"))
            badge.accent = vj::XmlHelpers::parseColour (element->getStringAttribute ("color"), badge.accent);

        if (element->hasAttribute ("id"))
            badge.setComponentID (element->getStringAttribute ("id"));

        parent.addAndMakeVisible (badge);
    }

    juce::Component* getJuceComponent() override { return &badge; }

private:
    class Badge : public juce::Component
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

    Badge badge;
};

VELOCITY_COMPONENT (StatusBadge, "StatusBadge")
