#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <melatonin_inspector/melatonin_inspector.h>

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
                        juce::AudioProcessorValueTreeState& apvts,
                        VelocityLookAndFeel* lookAndFeel = nullptr);

        ~VelocityLayout();

        bool loadFromString (const juce::String& xmlString, bool applyWindowSize = true);
        bool loadFromFile (const juce::File& layoutFile, bool applyWindowSize = true);

        void toggleInspector();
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
        void captureDesignBounds();
        void clearLayout();
        void parseTheme (const juce::XmlElement& rootXml);
        void buildFromContainer (const juce::XmlElement& containerElement);

        static juce::Component* findComponentByIdRecursive (juce::Component& root,
                                                            const juce::String& componentId);

        juce::Component& parent;
        juce::AudioProcessorValueTreeState& apvts;
        VelocityLookAndFeel* lookAndFeel = nullptr;

        AttachmentPool attachmentPool;
        LayoutContext context;

        juce::Colour backgroundColor { juce::Colour (0xFF131314) };
        juce::OwnedArray<VelocityComponent> vjComponents;
        juce::Array<juce::Rectangle<int>> designBounds;
        std::unique_ptr<melatonin::Inspector> inspector;
        juce::String lastError;
        int designWidth = 800;
        int designHeight = 540;
    };

}
