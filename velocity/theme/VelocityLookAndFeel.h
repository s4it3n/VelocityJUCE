#pragma once

#include "../layout/VelocityComponent.h"
#include <juce_gui_basics/juce_gui_basics.h>

namespace vj
{

    struct ThemeConfig
    {
        juce::Colour background { 0xFF1E1F22 };
        juce::Colour panel { 0xFF2B2D30 };
        juce::Colour border { 0xFF393B40 };
        juce::Colour primary { 0xFF3574F0 };
        juce::Colour text { 0xFFDFE1E5 };
        juce::Colour textMuted { 0xFF808896 };
        juce::Colour knobTrack { 0xFF18191B };
        float cornerRadius { 4.0f };
    };

    class VelocityLookAndFeel final : public juce::LookAndFeel_V4
    {
    public:
        VelocityLookAndFeel()
        {
            applyConfig (ThemeConfig{});
        }

        void applyConfig (const ThemeConfig& config)
        {
            themeConfig = config;

            setColour (juce::ResizableWindow::backgroundColourId, themeConfig.background);
            setColour (juce::Label::textColourId, themeConfig.text);
            setColour (juce::TextButton::textColourOffId, themeConfig.text);
            setColour (juce::TextButton::textColourOnId, themeConfig.text);
            setColour (juce::TextButton::buttonColourId, themeConfig.panel);
            setColour (juce::TextButton::buttonOnColourId, themeConfig.primary);
            setColour (juce::ToggleButton::textColourId, themeConfig.text);
            setColour (juce::ToggleButton::tickColourId, themeConfig.primary);
            setColour (juce::ToggleButton::tickDisabledColourId, themeConfig.textMuted);
            setColour (juce::ComboBox::backgroundColourId, themeConfig.panel);
            setColour (juce::ComboBox::outlineColourId, themeConfig.border);
            setColour (juce::ComboBox::textColourId, themeConfig.text);
            setColour (juce::ComboBox::arrowColourId, themeConfig.textMuted);
            setColour (juce::PopupMenu::backgroundColourId, themeConfig.panel);
            setColour (juce::PopupMenu::headerTextColourId, themeConfig.primary);
            setColour (juce::PopupMenu::textColourId, themeConfig.text);
            setColour (juce::PopupMenu::highlightedBackgroundColourId, themeConfig.primary);
            setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
        }

        bool parseThemeElement (const juce::XmlElement& themeElement)
        {
            if (! themeElement.hasTagName ("Theme"))
                return false;

            ThemeConfig config = themeConfig;

            if (themeElement.hasAttribute ("background"))
                config.background = XmlHelpers::parseColour (themeElement.getStringAttribute ("background"), config.background);

            if (themeElement.hasAttribute ("primary"))
                config.primary = XmlHelpers::parseColour (themeElement.getStringAttribute ("primary"), config.primary);

            if (themeElement.hasAttribute ("text"))
                config.text = XmlHelpers::parseColour (themeElement.getStringAttribute ("text"), config.text);

            if (themeElement.hasAttribute ("panel"))
                config.panel = XmlHelpers::parseColour (themeElement.getStringAttribute ("panel"), config.panel);

            if (themeElement.hasAttribute ("border"))
                config.border = XmlHelpers::parseColour (themeElement.getStringAttribute ("border"), config.border);

            if (themeElement.hasAttribute ("cornerRadius"))
                config.cornerRadius = (float) themeElement.getDoubleAttribute ("cornerRadius", config.cornerRadius);

            applyConfig (config);
            return true;
        }

        const ThemeConfig& getThemeConfig() const { return themeConfig; }

        void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                               float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                               juce::Slider& slider) override
        {
            auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat();
            auto diameter = juce::jmin (bounds.getWidth(), bounds.getHeight()) - 8.0f;
            auto radius = diameter * 0.5f;
            auto centre = bounds.getCentre();

            auto trackThickness = 4.5f;
            auto arcRadius = radius - trackThickness;

            juce::Path backgroundArc;
            backgroundArc.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                                         rotaryStartAngle, rotaryEndAngle, true);

            g.setColour (themeConfig.knobTrack);
            g.strokePath (backgroundArc, juce::PathStrokeType (trackThickness, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

            auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

            if (slider.isEnabled())
            {
                juce::Path valueArc;
                valueArc.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                                        rotaryStartAngle, angle, true);

                g.setColour (themeConfig.primary);
                g.strokePath (valueArc, juce::PathStrokeType (trackThickness, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            }

            auto dialRadius = arcRadius - 6.0f;
            juce::Rectangle<float> dialBounds (centre.x - dialRadius, centre.y - dialRadius, dialRadius * 2.0f, dialRadius * 2.0f);

            g.setColour (themeConfig.panel);
            g.fillEllipse (dialBounds);

            g.setColour (themeConfig.border);
            g.drawEllipse (dialBounds, 1.2f);

            juce::Path pointer;
            auto pointerLength = dialRadius * 0.65f;
            pointer.startNewSubPath (centre);
            pointer.lineTo (centre.x + pointerLength * std::sin (angle),
                            centre.y - pointerLength * std::cos (angle));

            g.setColour (slider.isEnabled() ? themeConfig.text : themeConfig.textMuted);
            g.strokePath (pointer, juce::PathStrokeType (2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }

        void drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                   const juce::Colour& backgroundColour,
                                   bool shouldDrawButtonAsHighlighted,
                                   bool shouldDrawButtonAsDown) override
        {
            // ToggleButtons draw their own tick box; skip the filled TextButton chrome.
            if (dynamic_cast<juce::ToggleButton*> (&button) != nullptr)
                return;

            auto bounds = button.getLocalBounds().toFloat();
            auto cornerRadius = themeConfig.cornerRadius;

            juce::Colour fillColour = backgroundColour;

            if (button.getToggleState())
                fillColour = themeConfig.primary;
            else if (shouldDrawButtonAsDown)
                fillColour = themeConfig.primary.darker (0.2f);
            else if (shouldDrawButtonAsHighlighted)
                fillColour = button.getToggleState() ? themeConfig.primary.brighter (0.08f)
                                                     : themeConfig.panel.brighter (0.1f);

            g.setColour (fillColour);
            g.fillRoundedRectangle (bounds, cornerRadius);

            g.setColour (button.getToggleState() ? themeConfig.primary : themeConfig.border);
            g.drawRoundedRectangle (bounds.reduced (0.5f), cornerRadius, 1.0f);
        }

        void drawTickBox (juce::Graphics& g, juce::Component& component,
                          float x, float y, float w, float h,
                          bool ticked, bool isEnabled,
                          bool shouldDrawButtonAsHighlighted,
                          bool shouldDrawButtonAsDown) override
        {
            juce::ignoreUnused (component, shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);

            auto box = juce::Rectangle<float> (x, y, w, h).reduced (1.0f);
            const float corner = juce::jmin (themeConfig.cornerRadius, box.getHeight() * 0.25f);

            g.setColour (isEnabled ? themeConfig.knobTrack : themeConfig.knobTrack.withMultipliedAlpha (0.5f));
            g.fillRoundedRectangle (box, corner);

            g.setColour (isEnabled ? themeConfig.border : themeConfig.border.withMultipliedAlpha (0.5f));
            g.drawRoundedRectangle (box, corner, 1.0f);

            if (ticked)
            {
                g.setColour (isEnabled ? themeConfig.primary
                                       : component.findColour (juce::ToggleButton::tickDisabledColourId));

                auto tick = box.reduced (box.getWidth() * 0.22f);
                juce::Path path;
                path.startNewSubPath (tick.getX(), tick.getCentreY());
                path.lineTo (tick.getCentreX() - 1.0f, tick.getBottom());
                path.lineTo (tick.getRight(), tick.getY());

                g.strokePath (path, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved,
                                                          juce::PathStrokeType::rounded));
            }
        }

        void drawComboBox (juce::Graphics& g, int width, int height, bool isButtonDown,
                           int buttonX, int buttonY, int buttonW, int buttonH,
                           juce::ComboBox& box) override
        {
            juce::ignoreUnused (isButtonDown);

            auto bounds = juce::Rectangle<float> (0.0f, 0.0f, (float) width, (float) height);
            auto cornerRadius = themeConfig.cornerRadius;

            g.setColour (box.findColour (juce::ComboBox::backgroundColourId));
            g.fillRoundedRectangle (bounds, cornerRadius);

            g.setColour (box.findColour (juce::ComboBox::outlineColourId));
            g.drawRoundedRectangle (bounds.reduced (0.5f), cornerRadius, 1.0f);

            juce::Path arrow;
            auto arrowArea = juce::Rectangle<float> ((float) buttonX, (float) buttonY, (float) buttonW, (float) buttonH).reduced (8.0f);
            auto centre = arrowArea.getCentre();

            arrow.startNewSubPath (centre.x - 4.0f, centre.y - 2.0f);
            arrow.lineTo (centre.x, centre.y + 2.0f);
            arrow.lineTo (centre.x + 4.0f, centre.y - 2.0f);

            g.setColour (box.findColour (juce::ComboBox::arrowColourId));
            g.strokePath (arrow, juce::PathStrokeType (1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }

    private:
        ThemeConfig themeConfig;
    };

}
