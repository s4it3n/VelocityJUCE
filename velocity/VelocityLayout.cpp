#include "VelocityLayout.h"
#include "MediaResources.h"

namespace vj
{

    VelocityLayout::VelocityLayout (juce::Component& parentComponent,
                                    juce::AudioProcessorValueTreeState& apvts,
                                    VelocityLookAndFeel* lookAndFeelIn)
        : parent (parentComponent),
          apvts (apvts),
          lookAndFeel (lookAndFeelIn),
          context { apvts, attachmentPool, lookAndFeel }
    {
        ensureBuiltinComponentsRegistered();
    }

    VelocityLayout::~VelocityLayout() = default;

    void VelocityLayout::clearLayout()
    {
        parent.removeAllChildren();
        vjComponents.clear();
        attachmentPool.clear();
        inspector.reset();
    }

    bool VelocityLayout::loadFromString (const juce::String& xmlString)
    {
        return parseAndBuild (xmlString);
    }

    bool VelocityLayout::loadFromFile (const juce::File& layoutFile)
    {
        if (! layoutFile.existsAsFile())
        {
            juce::Logger::writeToLog ("Velocity Error: Layout file not found: " + layoutFile.getFullPathName());
            return false;
        }

        return parseAndBuild (layoutFile.loadFileAsString());
    }

    void VelocityLayout::parseTheme (const juce::XmlElement& rootXml)
    {
        if (lookAndFeel == nullptr)
            return;

        if (auto* themeElement = rootXml.getChildByName ("Theme"))
            lookAndFeel->parseThemeElement (*themeElement);
    }

    void VelocityLayout::buildFromContainer (const juce::XmlElement& containerElement)
    {
        for (auto* element : containerElement.getChildIterator())
        {
            if (element->hasTagName ("Layout") || element->hasTagName ("Theme"))
                continue;

            const auto tagName = element->getTagName();
            std::unique_ptr<VelocityComponent> newComp = ComponentFactory::getInstance().createComponent (tagName);

            if (newComp != nullptr)
            {
                newComp->parse (element, context, parent);
                vjComponents.add (newComp.release());
            }
            else
            {
                juce::Logger::writeToLog ("Velocity Error: Unknown layout tag <" + tagName + ">");
            }
        }
    }

    bool VelocityLayout::parseAndBuild (const juce::String& xmlString)
    {
        auto xml = juce::XmlDocument::parse (xmlString);

        if (xml == nullptr)
        {
            juce::Logger::writeToLog ("Velocity Error: Failed to parse XML layout string. "
                                       "Check for invalid characters (e.g. unescaped '&' in attributes).");
            return false;
        }

        ensureBuiltinComponentsRegistered();
        clearLayout();

        context.lookAndFeel = lookAndFeel;

        if (! xml->hasTagName ("Window") && ! xml->hasTagName ("VelocityLayout"))
            juce::Logger::writeToLog ("Velocity Warning: Root tag is <" + xml->getTagName() + ">, expected <Window>");

        parseTheme (*xml);

        if (xml->hasAttribute ("width") && xml->hasAttribute ("height"))
            parent.setSize (xml->getIntAttribute ("width"), xml->getIntAttribute ("height"));

        if (xml->hasAttribute ("background"))
            backgroundColor = XmlHelpers::parseColour (xml->getStringAttribute ("background"), backgroundColor);

        const juce::XmlElement* containerElement = xml->getChildByName ("Layout");
        if (containerElement == nullptr)
            containerElement = xml.get();

        buildFromContainer (*containerElement);

        if (xml->getBoolAttribute ("inspect", false) || xml->getStringAttribute ("inspect") == "true")
        {
            inspector = std::make_unique<melatonin::Inspector> (parent);
            inspector->onClose = [this]() { inspector.reset(); };
            MediaResources::applyToWindowWithRetry (*inspector);
        }

        parent.resized();

        if (onLayoutReloaded)
            onLayoutReloaded();

        return true;
    }

    void VelocityLayout::toggleInspector()
    {
        if (inspector != nullptr)
        {
            inspector.reset();
        }
        else
        {
            inspector = std::make_unique<melatonin::Inspector> (parent);
            inspector->onClose = [this]() { inspector.reset(); };
            MediaResources::applyToWindowWithRetry (*inspector);
        }
    }

    void VelocityLayout::refreshWindowIcons()
    {
        if (inspector != nullptr)
            MediaResources::applyToWindowWithRetry (*inspector);
    }

    juce::Array<juce::Component*> VelocityLayout::getComponents() const
    {
        juce::Array<juce::Component*> activeViews;

        for (auto* vc : vjComponents)
            activeViews.add (vc->getJuceComponent());

        return activeViews;
    }

    juce::Component* VelocityLayout::findComponentById (const juce::String& componentId) const
    {
        return findComponentByIdRecursive (parent, componentId);
    }

    juce::Component* VelocityLayout::findComponentByIdRecursive (juce::Component& root,
                                                                 const juce::String& componentId)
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

}
