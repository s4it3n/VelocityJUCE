#include "VelocityLayout.h"
#include "MediaResources.h"
#include <cmath>
#include <functional>

namespace vj
{

    VelocityLayout::VelocityLayout (juce::Component& parentComponent,
                                    juce::AudioProcessorValueTreeState& apvtsIn,
                                    VelocityLookAndFeel* lookAndFeelIn)
        : parent (parentComponent),
          lookAndFeel (lookAndFeelIn),
          context { apvtsIn, attachmentPool, lookAndFeel }
    {
        refreshDebugChromeFlag();
        registerPluginComponents();
        ensureBuiltinComponentsRegistered();
    }

    bool VelocityLayout::isRunningInsidePluginBundle()
    {
        const auto path = juce::File::getSpecialLocation (juce::File::currentExecutableFile)
                              .getFullPathName();

        return path.containsIgnoreCase (".vst3")
            || path.containsIgnoreCase (".vst/")
            || path.containsIgnoreCase (".component")
            || path.containsIgnoreCase (".clap")
            || path.containsIgnoreCase (".aaxplugin");
    }

    void VelocityLayout::refreshDebugChromeFlag()
    {
        #if JUCE_DEBUG
        // Hosted plugins never show debugOnly chrome, even if wrapperType is still Undefined.
        if (isRunningInsidePluginBundle())
        {
            context.includeDebugChrome = false;
            return;
        }

        using W = juce::AudioProcessor::WrapperType;
        const auto loadedAs = juce::PluginHostType::getPluginLoadedAs();
        const auto wrapper = context.apvts.processor.wrapperType;

        if (loadedAs == W::wrapperType_Standalone || wrapper == W::wrapperType_Standalone)
        {
            context.includeDebugChrome = true;
            return;
        }

        if (loadedAs != W::wrapperType_Undefined
            || (wrapper != W::wrapperType_Undefined && wrapper != W::wrapperType_Standalone))
        {
            context.includeDebugChrome = false;
            return;
        }

        // Catch2 / no host wrapper: allow debugOnly so layout tests can see Inspector chrome.
        context.includeDebugChrome = true;
        #else
        context.includeDebugChrome = false;
        #endif
    }

    VelocityLayout::~VelocityLayout()
    {
        clearLayout();
    }

    void VelocityLayout::clearLayout()
    {
        #if JUCE_DEBUG
        inspector.reset();
        #endif
        attachmentPool.clear();

        for (auto* vc : vjComponents)
        {
            if (auto* juceComp = vc->getJuceComponent())
                parent.removeChildComponent (juceComp);
        }

        vjComponents.clear();
    }

    bool VelocityLayout::loadFromString (const juce::String& xmlString, bool applyWindowSize)
    {
        return parseAndBuild (xmlString, applyWindowSize);
    }

    bool VelocityLayout::loadFromFile (const juce::File& layoutFile, bool applyWindowSize)
    {
        if (! layoutFile.existsAsFile())
        {
            lastError = "Layout file not found: " + layoutFile.getFullPathName();
            juce::Logger::writeToLog ("Velocity Error: " + lastError);
            return false;
        }

        return parseAndBuild (layoutFile.loadFileAsString(), applyWindowSize);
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

            if (! XmlHelpers::shouldInclude (*element, context.includeDebugChrome))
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

    bool VelocityLayout::parseAndBuild (const juce::String& xmlString, bool applyWindowSize)
    {
        auto xml = juce::XmlDocument::parse (xmlString);

        if (xml == nullptr)
        {
            lastError = "Failed to parse XML. Check for invalid characters (e.g. unescaped '&' in attributes).";
            juce::Logger::writeToLog ("Velocity Error: " + lastError);
            return false;
        }

        lastError.clear();
        ensureBuiltinComponentsRegistered();
        clearLayout();

        refreshDebugChromeFlag();
        context.lookAndFeel = lookAndFeel;

        if (! xml->hasTagName ("Window") && ! xml->hasTagName ("VelocityLayout"))
            juce::Logger::writeToLog ("Velocity Warning: Root tag is <" + xml->getTagName() + ">, expected <Window>");

        parseTheme (*xml);

        if (xml->hasAttribute ("width"))
            designWidth = juce::jmax (1, xml->getIntAttribute ("width"));

        if (xml->hasAttribute ("height"))
            designHeight = juce::jmax (1, xml->getIntAttribute ("height"));

        // resizable / resize: true = user can drag the editor; false = fixed design size
        if (xml->hasAttribute ("resizable"))
            windowResizable = xml->getBoolAttribute ("resizable", true)
                           || xml->getStringAttribute ("resizable").equalsIgnoreCase ("true");
        else if (xml->hasAttribute ("resize"))
            windowResizable = xml->getBoolAttribute ("resize", true)
                           || xml->getStringAttribute ("resize").equalsIgnoreCase ("true");
        else
            windowResizable = true;

        if (applyWindowSize)
            parent.setSize (designWidth, designHeight);

        if (xml->hasAttribute ("background"))
            backgroundColor = XmlHelpers::parseColour (xml->getStringAttribute ("background"), backgroundColor);

        const juce::XmlElement* containerElement = xml->getChildByName ("Layout");
        if (containerElement == nullptr)
            containerElement = xml.get();

        buildFromContainer (*containerElement);
        captureDesignBounds();

        #if JUCE_DEBUG
        if (xml->getBoolAttribute ("inspect", false) || xml->getStringAttribute ("inspect") == "true")
            openInspector();
        #endif

        relayout();

        if (onLayoutReloaded)
            onLayoutReloaded();

        return true;
    }

    void VelocityLayout::captureDesignBounds()
    {
        designBounds.clear();

        for (auto* vc : vjComponents)
        {
            if (auto* juceComp = vc->getJuceComponent())
                designBounds.add (juceComp->getBounds());
            else
                designBounds.add ({});
        }
    }

    void VelocityLayout::relayout()
    {
        if (designWidth <= 0 || designHeight <= 0)
            return;

        const float scaleX = (float) parent.getWidth() / (float) designWidth;
        const float scaleY = (float) parent.getHeight() / (float) designHeight;

        const int count = juce::jmin (vjComponents.size(), designBounds.size());

        for (int i = 0; i < count; ++i)
        {
            auto* juceComp = vjComponents[i]->getJuceComponent();

            if (juceComp == nullptr)
                continue;

            const auto design = designBounds[i];
            juceComp->setBounds ((int) std::round ((double) design.getX() * (double) scaleX),
                                 (int) std::round ((double) design.getY() * (double) scaleY),
                                 juce::jmax (1, (int) std::round ((double) design.getWidth() * (double) scaleX)),
                                 juce::jmax (1, (int) std::round ((double) design.getHeight() * (double) scaleY)));
        }
    }

    void VelocityLayout::toggleInspector()
    {
        setInspectorOpen (! isInspectorOpen());
    }

    bool VelocityLayout::isInspectorOpen() const
    {
        #if JUCE_DEBUG
        return inspector != nullptr;
        #else
        return false;
        #endif
    }

    void VelocityLayout::setInspectorOpen (bool shouldBeOpen)
    {
        #if JUCE_DEBUG
        if (shouldBeOpen == isInspectorOpen())
            return;

        if (shouldBeOpen)
            openInspector();
        else
            inspector.reset();

        if (onInspectorChanged)
            onInspectorChanged (shouldBeOpen);
        #else
        juce::ignoreUnused (shouldBeOpen);
        #endif
    }

    #if JUCE_DEBUG
    void VelocityLayout::openInspector()
    {
        inspector = std::make_unique<melatonin::Inspector> (parent, true);
        inspector->onClose = [this]()
        {
            inspector.reset();

            if (onInspectorChanged)
                onInspectorChanged (false);
        };
        MediaResources::applyToWindowWithRetry (*inspector);
    }
    #endif

    void VelocityLayout::refreshWindowIcons()
    {
        #if JUCE_DEBUG
        if (inspector != nullptr)
            MediaResources::applyToWindowWithRetry (*inspector);
        #endif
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
