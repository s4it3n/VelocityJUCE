#pragma once

#include "VelocityComponent.h"
#include "../LayoutContext.h"
#include <type_traits>

namespace vj
{

    /** Fills in the redundant XML parse work: bounds, id, parent, parameterId.
        You only implement setup() for widget-specific behaviour. */
    template <typename JuceType>
    class Widget : public VelocityComponent
    {
    public:
        static_assert (std::is_base_of_v<juce::Component, JuceType>,
                       "vj::Widget<> must wrap a juce::Component");

        void parse (const juce::XmlElement* element,
                    LayoutContext& context,
                    juce::Component& parent) override final
        {
            jassert (element != nullptr);

            applyPlacement (*element, context);

            if (element->hasAttribute ("id"))
                view.setComponentID (element->getStringAttribute ("id"));

            setup (*element, context);
            bindParameter (*element, context);
            parent.addAndMakeVisible (view);
        }

        juce::Component* getJuceComponent() override final { return &view; }

        JuceType view;

    protected:
        virtual juce::Rectangle<int> defaultBounds() const { return { 0, 0, 80, 24 }; }

        /** Widget-specific options. Bounds, id, and addAndMakeVisible are already done. */
        virtual void setup (const juce::XmlElement&, LayoutContext&) {}

        void applyPlacement (const juce::XmlElement& element, LayoutContext& context)
        {
            const auto bounds = XmlHelpers::parseBounds (&element, defaultBounds());

            if (! context.useFlexLayout)
                view.setBounds (bounds);
            else
                view.setSize (juce::jmax (1, bounds.getWidth()),
                              juce::jmax (1, bounds.getHeight()));
        }

        void bindParameter (const juce::XmlElement& element, LayoutContext& context)
        {
            if (! element.hasAttribute ("parameterId"))
                return;

            const auto parameterId = element.getStringAttribute ("parameterId");

            if constexpr (std::is_base_of_v<juce::Slider, JuceType>)
                context.attachments.attachSlider (context.apvts, parameterId, view);
            else if constexpr (std::is_base_of_v<juce::Button, JuceType>)
                context.attachments.attachButton (context.apvts, parameterId, view);
            else if constexpr (std::is_base_of_v<juce::ComboBox, JuceType>)
                context.attachments.attachComboBox (context.apvts, parameterId, view);
        }
    };

}
