#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "VelocityLayout.h"
#include "theme/VelocityTheme.h"

namespace vj {

    class VelocityEditor : public juce::AudioProcessorEditor
    {
    public:
        VelocityEditor (juce::AudioProcessor& processor,
                        juce::AudioProcessorValueTreeState& vts,
                        const char* xmlData,
                        int xmlSize)
            : juce::AudioProcessorEditor (&processor), layout (*this, vts)
        {
            initEditor();

            if (xmlData != nullptr && xmlSize > 0)
            {
                juce::String xmlString = juce::String::createStringFromData (xmlData, xmlSize);
                if (!layout.loadFromString (xmlString))
                {
                    setSize (800, 550);
                }
            }
            else
            {
                setSize (800, 550);
            }
        }

        VelocityEditor (juce::AudioProcessor& processor,
                        juce::AudioProcessorValueTreeState& vts,
                        const juce::String& xmlString)
            : juce::AudioProcessorEditor (&processor), layout (*this, vts)
        {
            initEditor();

            if (!layout.loadFromString (xmlString))
            {
                setSize (800, 550);
            }
        }

        ~VelocityEditor() override
        {
            setLookAndFeel (nullptr);
        }

        vj::VelocityLayout& getLayout() { return layout; }
        const vj::VelocityLayout& getLayout() const { return layout; }

        void paint (juce::Graphics& g) override
        {
            g.fillAll (layout.getBackgroundColor());
        }

        void resized() override
        {
        }

        bool keyPressed (const juce::KeyPress& key) override
        {
            if (key.getModifiers().isCommandDown() && (key.getKeyCode() == 'I' || key.getKeyCode() == 'i'))
            {
                layout.toggleInspector();
                return true;
            }
            return juce::AudioProcessorEditor::keyPressed (key);
        }

    private:
        void initEditor()
        {
            setLookAndFeel (&theme);
            setResizable (true, true);
            setResizeLimits (400, 300, 1920, 1080);
            setWantsKeyboardFocus (true);
        }

        vj::VelocityTheme theme;
        vj::VelocityLayout layout;
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VelocityEditor)
    };

}
