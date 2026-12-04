#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#if JUCE_DEBUG
#include <melatonin_inspector/melatonin_inspector.h>
#endif

#include "AttachmentPool.h"
#include "ComponentFactory.h"
#include "LayoutContext.h"
#include "layout/VelocityComponent.h"
#include "theme/VelocityLookAndFeel.h"

namespace vj
{
    void ensureBuiltinComponentsRegistered();

    class VelocityLayout
    {
    public:
        VelocityLayout (juce::Component& parentComponent,
                        juce::AudioProcessorValueTreeState& apvtsIn,
                        VelocityLookAndFeel* lookAndFeel = nullptr);

        ~VelocityLayout();

        bool loadFromString (const juce::String& xmlString, bool applyWindowSize = true);
        bool loadFromFile (const juce::File& layoutFile, bool applyWindowSize = true);

        void toggleInspector();
        #if JUCE_DEBUG
        /** Edit-layout mode: Melatonin overlay drag/resize on, parameter widgets ignore clicks. */
        void setLayoutEditingEnabled (bool enabled);
        void suppressInspectorOverlay();
        #endif
        void refreshWindowIcons();
        void relayout();

        juce::Array<juce::Component*> getComponents() const;
        juce::Component* findComponentById (const juce::String& componentId) const;

        juce::Colour getBackgroundColor() const { return backgroundColor; }
        juce::String getLastError() const { return lastError; }
        int getDesignWidth() const { return designWidth; }
        int getDesignHeight() const { return designHeight; }

        std::function<void()> onLayoutReloaded;

    private:
        bool parseAndBuild (const juce::String& xmlString, bool applyWindowSize);
        #if JUCE_DEBUG
        void openInspector (bool overlayEnabled);
        void setMelatoninDraggingEnabled (bool enabled);
        void setParameterWidgetsInteractive (bool interactive);
        bool hideMelatoninOverlay();
        #endif
        void captureDesignBounds();
        void clearLayout();
        void parseTheme (const juce::XmlElement& rootXml);
        void buildFromContainer (const juce::XmlElement& containerElement);

        static juce::Component* findComponentByIdRecursive (juce::Component& root,
                                                            const juce::String& componentId);

        juce::Component& parent;
        VelocityLookAndFeel* lookAndFeel = nullptr;

        AttachmentPool attachmentPool;
        LayoutContext context;

        juce::Colour backgroundColor { juce::Colour (0xFF131314) };
        juce::OwnedArray<VelocityComponent> vjComponents;
        juce::Array<juce::Rectangle<int>> designBounds;
        juce::String lastError;
        int designWidth = 800;
        int designHeight = 540;
        #if JUCE_DEBUG
        std::unique_ptr<melatonin::Inspector> inspector;
        bool layoutEditingEnabled = false;
        #endif
    };

}
