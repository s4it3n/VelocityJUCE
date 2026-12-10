#pragma once

#include "VelocityComponent.h"
#include "FlexLayout.h"
#include "../ComponentFactory.h"
#include "../LayoutContext.h"
#include "../theme/VelocityLookAndFeel.h"

namespace vj
{

    class PanelComponent final : public VelocityComponent, public juce::Component
    {
    public:
        PanelComponent() = default;
        ~PanelComponent() override = default;

        void parse (const juce::XmlElement* element,
                    LayoutContext& context,
                    juce::Component& parent) override
        {
            flexProps = FlexLayoutHelpers::parseContainer (*element);

            if (element->hasAttribute ("x") || element->hasAttribute ("y")
                || element->hasAttribute ("width") || element->hasAttribute ("height"))
            {
                setBounds (XmlHelpers::parseBounds (element, { 0, 0, 200, 200 }));
            }

            const auto& theme = getTheme (context);

            bgColor = theme.panel;
            borderColor = juce::Colours::transparentBlack;

            if (element->hasAttribute ("background"))
                bgColor = XmlHelpers::parseColour (element->getStringAttribute ("background"), theme.panel);

            if (element->hasAttribute ("border"))
                borderColor = XmlHelpers::parseColour (element->getStringAttribute ("border"), theme.border);

            if (element->hasAttribute ("title"))
                titleText = element->getStringAttribute ("title");

            if (element->hasAttribute ("id"))
                setComponentID (element->getStringAttribute ("id"));

            children.clear();
            childFlexProps.clear();
            flexChildren.clear();

            for (auto* childElement : element->getChildIterator())
            {
                if (! XmlHelpers::shouldInclude (*childElement, context.includeDebugChrome))
                    continue;

                auto tagName = childElement->getTagName();
                auto childComp = ComponentFactory::getInstance().createComponent (tagName);

                if (childComp == nullptr)
                {
                    juce::Logger::writeToLog ("Velocity Error: Unknown tag <" + tagName + "> inside Panel");
                    continue;
                }

                childFlexProps.add (FlexLayoutHelpers::parseChild (*childElement));

                LayoutContext childContext = context;
                childContext.useFlexLayout = flexProps.enabled;
                childComp->parse (childElement, childContext, *this);
                children.add (childComp.release());

                if (auto* juceChild = children.getLast()->getJuceComponent())
                    flexChildren.add (juceChild);
            }

            if (! flexProps.enabled)
                layoutAbsoluteChildren();

            parent.addAndMakeVisible (*this);

            if (flexProps.enabled)
                resized();
        }

        juce::Component* getJuceComponent() override { return this; }

        void resized() override
        {
            if (! flexProps.enabled)
                return;

            auto contentArea = getLocalBounds();

            if (titleText.isNotEmpty())
                contentArea.removeFromTop (26);

            contentArea = contentArea.reduced (flexProps.padding);
            FlexLayoutHelpers::performLayout (flexProps, contentArea, flexChildren, childFlexProps);
        }

        void paint (juce::Graphics& g) override
        {
            auto bounds = getLocalBounds().toFloat();
            const float cornerRadius = 8.0f;

            g.setColour (bgColor);
            g.fillRoundedRectangle (bounds, cornerRadius);

            if (borderColor != juce::Colours::transparentBlack)
            {
                g.setColour (borderColor);
                g.drawRoundedRectangle (bounds.reduced (0.5f), cornerRadius, 1.5f);
            }

            if (titleText.isNotEmpty())
            {
                g.setColour (findColour (juce::Label::textColourId));
                g.setFont (juce::FontOptions (14.0f));
                g.drawText (titleText, getLocalBounds().removeFromTop (26).reduced (10, 0),
                            juce::Justification::left, true);
            }
        }

    private:
        static const ThemeConfig& getTheme (LayoutContext& context)
        {
            if (context.lookAndFeel != nullptr)
                return context.lookAndFeel->getThemeConfig();

            static ThemeConfig defaults;
            return defaults;
        }

        void layoutAbsoluteChildren()
        {
            for (auto* child : children)
            {
                if (child == nullptr)
                    continue;

                if (auto* juceChild = child->getJuceComponent())
                    juceChild->toFront (false);
            }
        }

        FlexContainerProperties flexProps;
        juce::Colour bgColor { 0xFF252528 };
        juce::Colour borderColor { juce::Colours::transparentBlack };
        juce::String titleText;

        juce::OwnedArray<VelocityComponent> children;
        juce::Array<FlexChildProperties> childFlexProps;
        juce::Array<juce::Component*> flexChildren;
    };

}
