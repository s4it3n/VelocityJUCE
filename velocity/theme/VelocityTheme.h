#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace vj {

    class VelocityTheme : public juce::LookAndFeel_V4
    {
    public:
        static inline const juce::Colour bgDark           { 0xFF1E1F22 };
        static inline const juce::Colour bgPanel          { 0xFF2B2D30 };
        static inline const juce::Colour bgHeader         { 0xFF1E1F22 };
        static inline const juce::Colour borderDark       { 0xFF393B40 };
        static inline const juce::Colour accentBlue       { 0xFF3574F0 };
        static inline const juce::Colour accentBlueHover  { 0xFF4B85F6 };
        static inline const juce::Colour textPrimary      { 0xFFDFE1E5 };
        static inline const juce::Colour textMuted        { 0xFF808896 };
        static inline const juce::Colour knobTrack        { 0xFF18191B };

        VelocityTheme()
        {
            setColour (juce::ResizableWindow::backgroundColourId, bgDark);
            setColour (juce::Label::textColourId, textPrimary);
            setColour (juce::TextButton::textColourOffId, textPrimary);
            setColour (juce::TextButton::textColourOnId, textPrimary);
            setColour (juce::TextButton::buttonColourId, bgPanel);
            setColour (juce::TextButton::buttonOnColourId, accentBlue);
            setColour (juce::ComboBox::backgroundColourId, bgPanel);
            setColour (juce::ComboBox::outlineColourId, borderDark);
            setColour (juce::ComboBox::textColourId, textPrimary);
            setColour (juce::ComboBox::arrowColourId, textMuted);
            setColour (juce::PopupMenu::backgroundColourId, bgPanel);
            setColour (juce::PopupMenu::headerTextColourId, accentBlue);
            setColour (juce::PopupMenu::textColourId, textPrimary);
            setColour (juce::PopupMenu::highlightedBackgroundColourId, accentBlue);
            setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::white);
        }

        ~VelocityTheme() override = default;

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

            g.setColour (knobTrack);
            g.strokePath (backgroundArc, juce::PathStrokeType (trackThickness, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

            auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
            if (slider.isEnabled())
            {
                juce::Path valueArc;
                valueArc.addCentredArc (centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                                        rotaryStartAngle, angle, true);

                g.setColour (accentBlue);
                g.strokePath (valueArc, juce::PathStrokeType (trackThickness, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            }

            auto dialRadius = arcRadius - 6.0f;
            juce::Rectangle<float> dialBounds (centre.x - dialRadius, centre.y - dialRadius, dialRadius * 2.0f, dialRadius * 2.0f);

            g.setColour (bgPanel);
            g.fillEllipse (dialBounds);

            g.setColour (borderDark);
            g.drawEllipse (dialBounds, 1.2f);

            juce::Path pointer;
            auto pointerLength = dialRadius * 0.65f;
            pointer.startNewSubPath (centre);
            pointer.lineTo (centre.x + pointerLength * std::sin (angle),
                            centre.y - pointerLength * std::cos (angle));

            g.setColour (slider.isEnabled() ? textPrimary : textMuted);
            g.strokePath (pointer, juce::PathStrokeType (2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }

        void drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                   const juce::Colour& backgroundColour,
                                   bool shouldDrawButtonAsHighlighted,
                                   bool shouldDrawButtonAsDown) override
        {
            auto bounds = button.getLocalBounds().toFloat();
            auto cornerRadius = 4.0f;

            juce::Colour fillColour = backgroundColour;

            if (button.getToggleState())
                fillColour = accentBlue;
            else if (shouldDrawButtonAsDown)
                fillColour = accentBlue.darker (0.2f);
            else if (shouldDrawButtonAsHighlighted)
                fillColour = button.getToggleState() ? accentBlueHover : bgPanel.brighter (0.1f);

            g.setColour (fillColour);
            g.fillRoundedRectangle (bounds, cornerRadius);

            g.setColour (button.getToggleState() ? accentBlue : borderDark);
            g.drawRoundedRectangle (bounds.reduced (0.5f), cornerRadius, 1.0f);
        }

        void drawComboBox (juce::Graphics& g, int width, int height, bool isButtonDown,
                           int buttonX, int buttonY, int buttonW, int buttonH,
                           juce::ComboBox& box) override
        {
            juce::ignoreUnused (isButtonDown);

            auto bounds = juce::Rectangle<float> (0, 0, (float) width, (float) height);
            auto cornerRadius = 4.0f;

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
    };

}
