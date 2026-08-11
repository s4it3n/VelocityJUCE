#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <melatonin_inspector/melatonin_inspector.h>

#include "ComponentFactory.h"
#include "layout/VelocityComponent.h"

namespace vj
{
    void ensureBuiltinComponentsRegistered();

    class VelocityLayout
    {
    public:
        VelocityLayout (juce::Component& parentComponent, juce::AudioProcessorValueTreeState& vts)
            : parent (parentComponent), state (vts)
        {
            ensureBuiltinComponentsRegistered();
        }

        ~VelocityLayout() = default;

        bool loadFromString (const juce::String& xmlString)
        {
            auto xml = juce::XmlDocument::parse (xmlString);

            if (xml == nullptr)
            {
                juce::Logger::writeToLog ("Velocity Error: Failed to parse XML layout string. "
                                           "Check for invalid characters (e.g. unescaped '&' in attributes).");
                return false;
            }

            ensureBuiltinComponentsRegistered();

            parent.removeAllChildren();
            vjComponents.clear();
            inspector.reset();

            if (!xml->hasTagName ("Window") && !xml->hasTagName ("VelocityLayout"))
            {
                juce::Logger::writeToLog ("Velocity Warning: Root tag is <" + xml->getTagName() + ">, expected <Window>");
            }

            if (xml->hasAttribute ("width") && xml->hasAttribute ("height"))
            {
                parent.setSize (xml->getIntAttribute ("width"), xml->getIntAttribute ("height"));
            }

            if (xml->hasAttribute ("background"))
            {
                backgroundColor = XmlHelpers::parseColour (xml->getStringAttribute ("background"), backgroundColor);
            }

            const juce::XmlElement* containerElement = xml->getChildByName ("Layout");
            if (containerElement == nullptr)
                containerElement = xml.get();

            for (auto* element : containerElement->getChildIterator())
            {
                if (element->hasTagName ("Layout"))
                    continue;

                auto tagName = element->getTagName();

                std::unique_ptr<VelocityComponent> newComp = ComponentFactory::getInstance().createComponent (tagName);

                if (newComp != nullptr)
                {
                    newComp->parse (element, state, parent);
                    vjComponents.add (newComp.release());
                }
                else
                {
                    juce::Logger::writeToLog ("Velocity Error: Unknown layout tag <" + tagName + ">");
                }
            }

            if (xml->getBoolAttribute ("inspect", false) || xml->getStringAttribute ("inspect") == "true")
            {
                inspector = std::make_unique<melatonin::Inspector> (parent);
                inspector->onClose = [this]() { inspector.reset(); };
            }
            else
            {
                inspector.reset();
            }

            parent.resized();
            return true;
        }

        void toggleInspector()
        {
            if (inspector != nullptr)
            {
                inspector.reset();
            }
            else
            {
                inspector = std::make_unique<melatonin::Inspector> (parent);
                inspector->onClose = [this]() { inspector.reset(); };
            }
        }

        juce::Array<juce::Component*> getComponents() const
        {
            juce::Array<juce::Component*> activeViews;
            for (auto* vc : vjComponents)
            {
                activeViews.add (vc->getJuceComponent());
            }
            return activeViews;
        }

        juce::Component* findComponentById (const juce::String& componentId) const
        {
            return findComponentByIdRecursive (parent, componentId);
        }

        juce::Colour getBackgroundColor() const { return backgroundColor; }

    private:
        static juce::Component* findComponentByIdRecursive (juce::Component& root, const juce::String& componentId)
        {
            if (root.getComponentID() == componentId)
                return &root;

            for (int i = 0; i < root.getNumChildComponents(); ++i)
            {
                if (auto* match = findComponentByIdRecursive (*root.getChildComponent (i), componentId))
                    return match;
            }

            return nullptr;
        }

        juce::Component& parent;
        juce::AudioProcessorValueTreeState& state;
        juce::Colour backgroundColor { juce::Colour (0xFF131314) };

        juce::OwnedArray<VelocityComponent> vjComponents;
        std::unique_ptr<melatonin::Inspector> inspector;
    };

}
