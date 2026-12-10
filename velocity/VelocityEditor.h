#pragma once

#include <cmath>
#include <juce_gui_basics/juce_gui_basics.h>
#include "VelocityLayout.h"
#include "MediaResources.h"
#include "theme/VelocityLookAndFeel.h"
#if JUCE_DEBUG
#include "layout/DebugChromeBar.h"
#endif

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
              layout (layoutHost, apvts, &lookAndFeel),
              binaryXmlData (xmlData),
              binaryXmlSize (xmlSize)
        {
            addAndMakeVisible (layoutHost);
            initEditor();
            loadInitialLayout();
            syncFrameChrome();
        }

        VelocityEditor (juce::AudioProcessor& processorIn,
                        juce::AudioProcessorValueTreeState& apvts,
                        const juce::String& xmlString)
            : juce::AudioProcessorEditor (&processorIn),
              layout (layoutHost, apvts, &lookAndFeel)
        {
            addAndMakeVisible (layoutHost);
            initEditor();

            if (! layout.loadFromString (xmlString))
            {
                setSize (800, 550);
                repaint();
            }

            syncFrameChrome();
        }

        ~VelocityEditor() override
        {
            #if JUCE_DEBUG
            stopTimer();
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
            auto bounds = getLocalBounds();

            #if JUCE_DEBUG
            if (debugChrome != nullptr)
                debugChrome->setBounds (bounds.removeFromTop (DebugChromeBar::kHeight));
            #endif

            layoutHost.setBounds (bounds);
            layout.relayout();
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
        }

        void visibilityChanged() override
        {
            juce::AudioProcessorEditor::visibilityChanged();
            applyAppIcon();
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
            setWantsKeyboardFocus (true);

            layout.onLayoutReloaded = [this]()
            {
                syncFrameChrome();
                repaint();

                if (onLayoutReloaded)
                    onLayoutReloaded();
            };

            applyAppIcon();
        }

        /** Keep the AudioProcessorEditor sized to the layout design (hosts read this). */
        void syncFrameChrome()
        {
            #if JUCE_DEBUG
            if (layout.includesDebugChrome())
            {
                if (debugChrome == nullptr)
                {
                    const auto title = getAudioProcessor() != nullptr
                        ? getAudioProcessor()->getName()
                        : juce::String ("Velocity");

                    debugChrome = std::make_unique<DebugChromeBar> (title);
                    addAndMakeVisible (*debugChrome);
                    wireDebugChrome();
                }
            }
            else
            {
                debugChrome.reset();
            }
            #endif

            applyEditorSizeAndResizePolicy();
        }

        void applyEditorSizeAndResizePolicy()
        {
            const int width = juce::jmax (1, layout.getDesignWidth());
            int height = juce::jmax (1, layout.getDesignHeight());

            #if JUCE_DEBUG
            if (debugChrome != nullptr)
                height += DebugChromeBar::kHeight;
            #endif

            const bool resizable = layout.isWindowResizable();
            setResizable (resizable, resizable);

            if (resizable)
            {
                setResizeLimits (juce::jmin (400, width),
                                 juce::jmin (300, height),
                                 juce::jmax (1920, width),
                                 juce::jmax (1080, height));
            }
            else
            {
                setResizeLimits (width, height, width, height);
            }

            if (getWidth() != width || getHeight() != height)
                setSize (width, height);
            else
                resized();
        }

        #if JUCE_DEBUG
        void wireDebugChrome()
        {
            if (debugChrome == nullptr)
                return;

            debugChrome->setInspectorToggle (layout.isInspectorOpen());

            layout.onInspectorChanged = [this] (bool isOpen)
            {
                if (debugChrome != nullptr)
                    debugChrome->setInspectorToggle (isOpen);
            };

            debugChrome->onInspectorToggled = [this] (bool isOpen)
            {
                layout.setInspectorOpen (isOpen);
            };
        }
        #endif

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

            if (layoutChanged || mediaChanged)
            {
                if (layoutFile.existsAsFile())
                    layout.loadFromFile (layoutFile, false);

                applyAppIcon();
                layout.refreshWindowIcons();
                syncFrameChrome();
                repaint();
            }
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
        juce::Component layoutHost;
        VelocityLayout layout;

        const char* binaryXmlData = nullptr;
        int binaryXmlSize = 0;

        #if JUCE_DEBUG
        std::unique_ptr<DebugChromeBar> debugChrome;
        juce::File layoutFile;
        juce::File mediaDir;
        juce::Time lastLayoutModTime;
        juce::Time lastMediaModTime;
        #endif

        bool appIconApplied = false;
        int appIconAttempts = 0;
        static constexpr int maxAppIconAttempts = 50;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VelocityEditor)
    };

}
