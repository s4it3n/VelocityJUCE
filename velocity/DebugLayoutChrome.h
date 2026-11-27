#pragma once

#if JUCE_DEBUG

#include <juce_gui_basics/juce_gui_basics.h>

namespace vj
{

    /** Separate OS overlay (not a child of the plugin UI). Fixed size, not draggable. */
    class DebugLayoutToggle final : public juce::Component
    {
    public:
        std::function<void()> onEditModeChanged;

        DebugLayoutToggle()
        {
            setSize (kWidth, kHeight);
            setOpaque (true);
            setInterceptsMouseClicks (true, false);
            setBroughtToFrontOnMouseClick (false);
        }

        ~DebugLayoutToggle() override
        {
            if (isOnDesktop())
                removeFromDesktop();
        }

        bool isEditEnabled() const noexcept { return editEnabled; }

        void mouseUp (const juce::MouseEvent& e) override
        {
            if (! e.mouseWasDraggedSinceMouseDown() && getLocalBounds().contains (e.getPosition()))
            {
                editEnabled = ! editEnabled;
                repaint();

                if (onEditModeChanged)
                    onEditModeChanged();
            }
        }

        void paint (juce::Graphics& g) override
        {
            g.fillAll (juce::Colour (0xFF141414));

            auto bounds = getLocalBounds().toFloat().reduced (1.0f);
            g.setColour (juce::Colour (0xFFC9A227));
            g.drawRoundedRectangle (bounds, 5.0f, 1.0f);

            auto track = juce::Rectangle<float> (10.0f, 10.0f, 36.0f, 16.0f);
            g.setColour (editEnabled ? juce::Colour (0xFFC9A227) : juce::Colour (0xFF555555));
            g.fillRoundedRectangle (track, 8.0f);

            auto thumb = juce::Rectangle<float> (14.0f, 11.0f, 14.0f, 14.0f);
            if (editEnabled)
                thumb.translate (16.0f, 0.0f);
            g.setColour (juce::Colours::white);
            g.fillEllipse (thumb);

            g.setColour (juce::Colours::white);
            g.setFont (juce::FontOptions (13.0f, juce::Font::bold));
            g.drawText ("Edit layout",
                        getLocalBounds().withTrimmedLeft (52).withTrimmedRight (8),
                        juce::Justification::centredLeft,
                        false);
        }

        static constexpr int kWidth = 168;
        static constexpr int kHeight = 36;
        static constexpr int kMargin = 10;

    private:
        bool editEnabled = false;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DebugLayoutToggle)
    };

}

#endif
