#pragma once

#include "SwitchComponent.h"
#include "../MediaResources.h"
#include "../theme/VelocityLookAndFeel.h"

namespace vj
{

    /** Framework programmer bar for Standalone Debug. Not part of layout.xml. */
    class DebugChromeBar final : public juce::Component
    {
    public:
        static constexpr int kHeight = 48;

        explicit DebugChromeBar (juce::String productTitle)
            : titleText (std::move (productTitle))
        {
            setOpaque (true);

            logo = MediaResources::loadDrawable ("logo.png");

            inspectSwitch.setLabelText ("Inspector");
            inspectSwitch.setComponentID ("inspectButton");
            inspectSwitch.onClick = [this]()
            {
                if (onInspectorToggled)
                    onInspectorToggled (inspectSwitch.getToggleState());
            };
            addAndMakeVisible (inspectSwitch);
        }

        void setInspectorToggle (bool isOpen)
        {
            inspectSwitch.setToggleState (isOpen, juce::dontSendNotification);
        }

        std::function<void (bool isOpen)> onInspectorToggled;

        void paint (juce::Graphics& g) override
        {
            const auto& theme = themeFromLookAndFeel();
            auto bounds = getLocalBounds().toFloat();

            g.setColour (theme.panel);
            g.fillRoundedRectangle (bounds.reduced (0.5f), theme.cornerRadius);

            g.setColour (theme.border);
            g.drawRoundedRectangle (bounds.reduced (0.5f), theme.cornerRadius, 1.0f);

            auto row = getLocalBounds().reduced (8, 8);
            row.removeFromRight (118); // Inspector switch
            row.removeFromRight (8);

            auto logoArea = row.removeFromLeft (32);
            row.removeFromLeft (8);

            if (logo != nullptr)
                logo->drawWithin (g, logoArea.toFloat(), juce::RectanglePlacement::centred, 1.0f);

            auto liveArea = row.removeFromRight (72);
            row.removeFromRight (8);
            paintLiveBadge (g, liveArea.toFloat(), theme);

            g.setColour (theme.primary);
            g.setFont (juce::FontOptions (16.0f, juce::Font::bold));
            g.drawText (titleText, row, juce::Justification::centredLeft, true);
        }

        void resized() override
        {
            auto row = getLocalBounds().reduced (8, 10);
            inspectSwitch.setBounds (row.removeFromRight (118));
        }

    private:
        const ThemeConfig& themeFromLookAndFeel() const
        {
            if (auto* velocityLaf = dynamic_cast<VelocityLookAndFeel*> (&getLookAndFeel()))
                return velocityLaf->getThemeConfig();

            static ThemeConfig defaults;
            return defaults;
        }

        static void paintLiveBadge (juce::Graphics& g, juce::Rectangle<float> bounds, const ThemeConfig& theme)
        {
            juce::ignoreUnused (theme);
            const juce::Colour accent { 0xFF57965C };

            g.setColour (accent.withAlpha (0.18f));
            g.fillRoundedRectangle (bounds, 4.0f);

            g.setColour (accent);
            g.drawRoundedRectangle (bounds.reduced (0.5f), 4.0f, 1.0f);

            g.setColour (accent.brighter (0.35f));
            g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
            g.drawText ("LIVE", bounds, juce::Justification::centred, true);
        }

        juce::String titleText;
        std::unique_ptr<juce::Drawable> logo;
        SwitchView inspectSwitch;
    };

}
