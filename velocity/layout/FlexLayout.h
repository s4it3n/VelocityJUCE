#pragma once

#include "VelocityComponent.h"
#include <juce_gui_basics/juce_gui_basics.h>

namespace vj
{

    struct FlexChildProperties
    {
        float flexGrow = 0.0f;
        int width = 0;
        int height = 0;
    };

    struct FlexContainerProperties
    {
        bool enabled = false;
        juce::FlexBox::Direction direction = juce::FlexBox::Direction::row;
        juce::FlexBox::Wrap wrap = juce::FlexBox::Wrap::noWrap;
        juce::FlexBox::JustifyContent justifyContent = juce::FlexBox::JustifyContent::flexStart;
        juce::FlexBox::AlignItems alignItems = juce::FlexBox::AlignItems::stretch;
        juce::FlexBox::AlignContent alignContent = juce::FlexBox::AlignContent::stretch;
        int padding = 0;
        int gap = 0;
    };

    struct FlexLayoutHelpers
    {
        static bool isFlexContainer (const juce::XmlElement& element)
        {
            return element.getTagName() == "FlexPanel"
                || element.getStringAttribute ("layout").equalsIgnoreCase ("flex");
        }

        static FlexContainerProperties parseContainer (const juce::XmlElement& element)
        {
            FlexContainerProperties props;
            props.enabled = isFlexContainer (element);

            if (! props.enabled)
                return props;

            const auto directionStr = element.getStringAttribute ("flexDirection", "row").toLowerCase();
            props.direction = directionStr == "column" ? juce::FlexBox::Direction::column
                                                       : juce::FlexBox::Direction::row;

            const auto justifyStr = element.getStringAttribute ("justifyContent", "flexStart").toLowerCase();
            if (justifyStr == "center")
                props.justifyContent = juce::FlexBox::JustifyContent::center;
            else if (justifyStr == "flexend" || justifyStr == "flex_end")
                props.justifyContent = juce::FlexBox::JustifyContent::flexEnd;
            else if (justifyStr == "spacebetween" || justifyStr == "space_between")
                props.justifyContent = juce::FlexBox::JustifyContent::spaceBetween;
            else
                props.justifyContent = juce::FlexBox::JustifyContent::flexStart;

            const auto alignStr = element.getStringAttribute ("alignItems", "stretch").toLowerCase();
            if (alignStr == "flexstart" || alignStr == "flex_start")
                props.alignItems = juce::FlexBox::AlignItems::flexStart;
            else if (alignStr == "center")
                props.alignItems = juce::FlexBox::AlignItems::center;
            else if (alignStr == "flexend" || alignStr == "flex_end")
                props.alignItems = juce::FlexBox::AlignItems::flexEnd;
            else
                props.alignItems = juce::FlexBox::AlignItems::stretch;

            props.padding = element.getIntAttribute ("padding", 0);
            props.gap = element.getIntAttribute ("gap", 0);
            return props;
        }

        static FlexChildProperties parseChild (const juce::XmlElement& element)
        {
            FlexChildProperties props;
            props.flexGrow = (float) element.getDoubleAttribute ("flexGrow", 0.0);
            props.width = element.getIntAttribute ("width", 0);
            props.height = element.getIntAttribute ("height", 0);
            return props;
        }

        static void performLayout (const FlexContainerProperties& props,
                                   juce::Rectangle<int> bounds,
                                   const juce::Array<juce::Component*>& components,
                                   const juce::Array<FlexChildProperties>& childProps)
        {
            if (! props.enabled || components.isEmpty())
                return;

            juce::FlexBox flexBox;
            flexBox.flexDirection = props.direction;
            flexBox.flexWrap = props.wrap;
            flexBox.justifyContent = props.justifyContent;
            flexBox.alignItems = props.alignItems;
            flexBox.alignContent = props.alignContent;

            const bool isRow = props.direction == juce::FlexBox::Direction::row
                            || props.direction == juce::FlexBox::Direction::rowReverse;

            for (int i = 0; i < components.size(); ++i)
            {
                auto* comp = components[i];
                if (comp == nullptr)
                    continue;

                juce::FlexItem item (*comp);
                const auto& child = childProps.getReference (i);
                item.flexGrow = child.flexGrow;

                if (child.width > 0)
                {
                    item.width = (float) child.width;
                    item.minWidth = (float) child.width;
                }

                if (child.height > 0)
                {
                    item.height = (float) child.height;
                    item.minHeight = (float) child.height;
                }

                // Gap only between items — outer margins were eating panel width and clipping the right edge.
                if (props.gap > 0 && i < components.size() - 1)
                {
                    if (isRow)
                        item.margin.right = (float) props.gap;
                    else
                        item.margin.bottom = (float) props.gap;
                }

                flexBox.items.add (item);
            }

            flexBox.performLayout (bounds.toFloat());
        }
    };

}
