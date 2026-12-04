#pragma once

#include <cmath>
#include <juce_gui_basics/juce_gui_basics.h>
#include "VelocityLayout.h"
#include "MediaResources.h"
#include "theme/VelocityLookAndFeel.h"
#include "DebugLayoutChrome.h"

namespace vj
{

    class VelocityEditor final : public juce::AudioProcessorEditor
    #if JUCE_DEBUG
                                 , private juce::Timer
    #endif
    {
    public:
        VelocityEditor (juce::AudioProcessor& processorIn,
                        juce::AudioProcessorValueTreeState& apvts,
                        const char* xmlData,
                        int xmlSize)
            : juce::AudioProcessorEditor (&processorIn),
              layout (*this, apvts, &lookAndFeel),
              binaryXmlData (xmlData),
              binaryXmlSize (xmlSize)
        {
            initEditor();
            loadInitialLayout();
        }

        VelocityEditor (juce::AudioProcessor& processorIn,
                        juce::AudioProcessorValueTreeState& apvts,
                        const juce::String& xmlString)
            : juce::AudioProcessorEditor (&processorIn),
              layout (*this, apvts, &lookAndFeel)
        {
            initEditor();

            if (! layout.loadFromString (xmlString))
            {
                setSize (800, 550);
                repaint();
            }
        }

        ~VelocityEditor() override
        {
            #if JUCE_DEBUG
            stopTimer();
            debugToggle.setVisible (false);

            if (debugToggle.isOnDesktop())
                debugToggle.removeFromDesktop();
            #endif
            setLookAndFeel (nullptr);
        }

        vj::VelocityLayout& getLayout() { return layout; }
        const vj::VelocityLayout& getLayout() const { return layout; }

        void paint (juce::Graphics& g) override
        {
            g.fillAll (layout.getBackgroundColor());

            if (layout.getLastError().isNotEmpty())
            {
                auto banner = getLocalBounds().removeFromTop (48);
                g.setColour (juce::Colour (0xFF5C2B2B));
                g.fillRect (banner);
                g.setColour (juce::Colour (0xFFFFC4C4));
                g.setFont (juce::FontOptions (13.0f));
                g.drawFittedText ("Layout XML error: " + layout.getLastError(),
                                  banner.reduced (12, 4),
                                  juce::Justification::centredLeft,
                                  2);
            }
        }

        void resized() override
        {
            layout.relayout();

            #if JUCE_DEBUG
            pinDebugUi();
            #endif
        }

        void moved() override
        {
            juce::AudioProcessorEditor::moved();

            #if JUCE_DEBUG
            pinDebugUi();
            #endif
        }

        void parentHierarchyChanged() override
        {
            juce::AudioProcessorEditor::parentHierarchyChanged();

            if (findParentComponentOfClass<juce::DocumentWindow>() != nullptr)
            {
                appIconApplied = false;
                appIconAttempts = 0;
            }

            applyAppIcon();

            #if JUCE_DEBUG
            pinDebugUi();
            #endif
        }

        void visibilityChanged() override
        {
            juce::AudioProcessorEditor::visibilityChanged();
            applyAppIcon();

            #if JUCE_DEBUG
            pinDebugUi();
            #endif
        }

        bool keyPressed (const juce::KeyPress& key) override
        {
            #if JUCE_DEBUG
            if (key.getModifiers().isCommandDown() && (key.getKeyCode() == 'I' || key.getKeyCode() == 'i'))
            {
                layout.toggleInspector();
                return true;
            }
            #endif

            return juce::AudioProcessorEditor::keyPressed (key);
        }

        std::function<void()> onLayoutReloaded;

    private:
        void initEditor()
        {
            setLookAndFeel (&lookAndFeel);
            setResizable (true, true);
            setResizeLimits (400, 300, 1920, 1080);
            setWantsKeyboardFocus (true);

            layout.onLayoutReloaded = [this]()
            {
                #if JUCE_DEBUG
                layout.setLayoutEditingEnabled (debugToggle.isEditEnabled());
                pinDebugUi();
                #endif
                repaint();

                if (onLayoutReloaded)
                    onLayoutReloaded();
            };

            applyAppIcon();

            #if JUCE_DEBUG
            debugToggle.onEditModeChanged = [this]
            {
                layout.setLayoutEditingEnabled (debugToggle.isEditEnabled());
                pinDebugUi();
            };
            pinDebugUi();
            #endif
        }

        void loadInitialLayout()
        {
            #if JUCE_DEBUG
            layoutFile = findLayoutFile();

            if (layoutFile.existsAsFile())
            {
                lastLayoutModTime = layoutFile.getLastModificationTime();
                mediaDir = MediaResources::findMediaDirectory();
                lastMediaModTime = newestMediaModTime();

                if (! layout.loadFromFile (layoutFile))
                    setSize (800, 550);

                pinDebugUi();
                startTimerHz (2);
                return;
            }
            #endif

            loadFromBinaryData();
        }

        void loadFromBinaryData()
        {
            if (binaryXmlData != nullptr && binaryXmlSize > 0)
            {
                const juce::String xmlString = juce::String::createStringFromData (binaryXmlData, binaryXmlSize);

                if (! layout.loadFromString (xmlString))
                {
                    setSize (800, 550);
                    repaint();
                }
            }
            else
            {
                setSize (800, 550);
            }
        }

        #if JUCE_DEBUG
        static juce::File findLayoutFile()
        {
            const juce::String relativePath = "plugin/src/main/res/layout/layout.xml";

            juce::Array<juce::File> candidates;
            candidates.add (juce::File::getCurrentWorkingDirectory().getChildFile (relativePath));

            if (auto exeDir = juce::File::getSpecialLocation (juce::File::currentExecutableFile).getParentDirectory();
                exeDir.exists())
            {
                auto dir = exeDir;

                for (int depth = 0; depth < 8; ++depth)
                {
                    candidates.add (dir.getChildFile (relativePath));

                    if (dir.getChildFile ("CMakeLists.txt").existsAsFile())
                        break;

                    dir = dir.getParentDirectory();
                }
            }

            for (auto& candidate : candidates)
            {
                if (candidate.existsAsFile())
                    return candidate;
            }

            return candidates.getFirst();
        }

        juce::Time newestMediaModTime() const
        {
            juce::Time newest;

            if (! mediaDir.isDirectory())
                return newest;

            for (const auto& file : mediaDir.findChildFiles (juce::File::findFiles, false))
            {
                const auto modTime = file.getLastModificationTime();

                if (modTime > newest)
                    newest = modTime;
            }

            return newest;
        }

        void timerCallback() override
        {
            bool layoutChanged = false;
            bool mediaChanged = false;

            if (layoutFile.existsAsFile())
            {
                const auto modTime = layoutFile.getLastModificationTime();

                if (modTime > lastLayoutModTime)
                {
                    lastLayoutModTime = modTime;
                    layoutChanged = true;
                }
            }

            if (mediaDir.isDirectory())
            {
                const auto modTime = newestMediaModTime();

                if (modTime > lastMediaModTime)
                {
                    lastMediaModTime = modTime;
                    mediaChanged = true;
                    appIconApplied = false;
                    appIconAttempts = 0;
                }
            }

            pinDebugUi();

            if (layoutChanged || mediaChanged)
            {
                if (layoutFile.existsAsFile())
                    layout.loadFromFile (layoutFile, false);

                applyAppIcon();
                layout.refreshWindowIcons();
                layout.relayout();
                pinDebugUi();
                repaint();
            }
        }

        void pinDebugUi()
        {
            if (! debugToggle.isEditEnabled())
                layout.suppressInspectorOverlay();

            if (! isShowing())
            {
                debugToggle.setVisible (false);
                return;
            }

            if (! debugToggle.isOnDesktop())
                debugToggle.addToDesktop (juce::ComponentPeer::windowIsTemporary
                                          | juce::ComponentPeer::windowIgnoresKeyPresses);

            debugToggle.setAlwaysOnTop (true);
            debugToggle.setVisible (true);
            debugToggle.setSize (DebugLayoutToggle::kWidth, DebugLayoutToggle::kHeight);

            const auto pos = localPointToGlobal (
                juce::Point<int> (getWidth() - DebugLayoutToggle::kWidth - DebugLayoutToggle::kMargin,
                                  DebugLayoutToggle::kMargin));
            debugToggle.setTopLeftPosition (pos);
        }
        #endif

        void applyAppIcon()
        {
            if (appIconApplied || appIconAttempts >= maxAppIconAttempts)
                return;

            ++appIconAttempts;

            if (auto* window = findParentComponentOfClass<juce::DocumentWindow>())
            {
                MediaResources::applyToWindowWithRetry (*window);
                appIconApplied = true;
                return;
            }

            scheduleAppIconRetry();
        }

        void scheduleAppIconRetry()
        {
            juce::Component::SafePointer<VelocityEditor> safeThis (this);

            juce::Timer::callAfterDelay (100, [safeThis]()
            {
                if (safeThis != nullptr)
                    safeThis->applyAppIcon();
            });
        }

        VelocityLookAndFeel lookAndFeel;
        VelocityLayout layout;

        const char* binaryXmlData = nullptr;
        int binaryXmlSize = 0;

        #if JUCE_DEBUG
        juce::File layoutFile;
        juce::File mediaDir;
        juce::Time lastLayoutModTime;
        juce::Time lastMediaModTime;
        DebugLayoutToggle debugToggle;
        #endif

        bool appIconApplied = false;
        int appIconAttempts = 0;
        static constexpr int maxAppIconAttempts = 50;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VelocityEditor)
    };

}
