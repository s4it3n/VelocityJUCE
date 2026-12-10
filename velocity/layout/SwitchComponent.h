#pragma once

#include "VelocityComponent.h"
#include "../LayoutContext.h"
#include "../theme/VelocityLookAndFeel.h"
#include <cmath>

namespace vj
{

    /** Pill track + circular knob switch (Material / iOS style). */
    class SwitchView final : public juce::Button, private juce::Timer
    {
    public:
        SwitchView()
            : juce::Button ("switch")
        {
            setClickingTogglesState (true);
            setOpaque (false);
        }

        ~SwitchView() override { stopTimer(); }

        void setLabelText (const juce::String& textIn)
        {
            labelText = textIn;
            setButtonText (textIn);
            repaint();
        }

        void paintButton (juce::Graphics& g,
                          bool shouldDrawButtonAsHighlighted,
                          bool shouldDrawButtonAsDown) override
        {
            juce::ignoreUnused (shouldDrawButtonAsDown);

            const auto& theme = themeFromLookAndFeel();
            auto bounds = getLocalBounds().toFloat();

            if (labelText.isNotEmpty())
            {
                auto labelArea = bounds.removeFromLeft (bounds.getWidth() - switchWidth (bounds.getHeight()) - 8.0f);
                g.setColour (isEnabled() ? theme.text : theme.textMuted);
                g.setFont (juce::FontOptions (13.0f));
                g.drawText (labelText, labelArea, juce::Justification::centredRight, true);
            }

            paintSwitch (g, bounds, theme, shouldDrawButtonAsHighlighted);
        }

        void buttonStateChanged() override
        {
            juce::Button::buttonStateChanged();
            startTimerHz (60);
        }

    private:
        static float switchWidth (float height)
        {
            return juce::jmax (36.0f, height * 1.75f);
        }

        const ThemeConfig& themeFromLookAndFeel() const
        {
            if (auto* velocityLaf = dynamic_cast<VelocityLookAndFeel*> (&getLookAndFeel()))
                return velocityLaf->getThemeConfig();

            static ThemeConfig defaults;
            return defaults;
        }

        void paintSwitch (juce::Graphics& g,
                          juce::Rectangle<float> area,
                          const ThemeConfig& theme,
                          bool highlighted)
        {
            const float height = juce::jmin (area.getHeight(), 28.0f);
            const float width = switchWidth (height);
            auto track = juce::Rectangle<float> (area.getRight() - width,
                                                 area.getCentreY() - height * 0.5f,
                                                 width,
                                                 height)
                             .reduced (1.0f);

            const float corner = track.getHeight() * 0.5f;
            const float t = knobPos;
            const auto trackColour = theme.border.interpolatedWith (theme.primary, t)
                                         .brighter (highlighted ? 0.08f : 0.0f);

            // Recessed track
            g.setColour (trackColour.darker (0.35f).withMultipliedAlpha (0.55f));
            g.fillRoundedRectangle (track.translated (0.0f, 0.8f), corner);

            g.setColour (trackColour);
            g.fillRoundedRectangle (track, corner);

            // Soft inset along the top edge
            g.setColour (juce::Colours::black.withAlpha (0.22f));
            g.drawRoundedRectangle (track.reduced (0.5f), corner, 1.0f);

            const float knobPad = 2.5f;
            const float knobSize = track.getHeight() - knobPad * 2.0f;
            const float travel = track.getWidth() - knobSize - knobPad * 2.0f;
            const float knobX = track.getX() + knobPad + travel * t;
            const float knobY = track.getY() + knobPad;
            auto knob = juce::Rectangle<float> (knobX, knobY, knobSize, knobSize);

            // Knob drop shadow
            g.setColour (juce::Colours::black.withAlpha (0.35f));
            g.fillEllipse (knob.translated (0.0f, 1.2f).expanded (0.4f));

            g.setColour (juce::Colours::white);
            g.fillEllipse (knob);

            g.setColour (juce::Colours::white.darker (0.08f).withAlpha (0.9f));
            g.drawEllipse (knob.reduced (0.4f), 1.0f);
        }

        void timerCallback() override
        {
            const float target = getToggleState() ? 1.0f : 0.0f;
            knobPos += (target - knobPos) * 0.38f;

            if (std::abs (target - knobPos) < 0.01f)
            {
                knobPos = target;
                stopTimer();
            }

            repaint();
        }

        juce::String labelText;
        float knobPos = 0.0f;
    };

    class SwitchComponent final : public VelocityComponent
    {
    public:
        SwitchComponent() = default;
        ~SwitchComponent() override = default;

        void parse (const juce::XmlElement* element,
                    LayoutContext& context,
                    juce::Component& parent) override
        {
            if (! context.useFlexLayout)
                switchView.setBounds (XmlHelpers::parseBounds (element, { 0, 0, 48, 26 }));

            if (element->hasAttribute ("text"))
                switchView.setLabelText (element->getStringAttribute ("text"));

            if (element->hasAttribute ("id"))
                switchView.setComponentID (element->getStringAttribute ("id"));

            if (element->hasAttribute ("parameterId"))
                context.attachments.attachButton (context.apvts,
                                                  element->getStringAttribute ("parameterId"),
                                                  switchView);

            parent.addAndMakeVisible (switchView);
        }

        juce::Component* getJuceComponent() override { return &switchView; }

    private:
        SwitchView switchView;
    };

}
