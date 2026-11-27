#pragma once

#include "VelocityComponent.h"
#include "../LayoutContext.h"
#include "../MediaResources.h"

namespace vj
{

    class ImageComponent final : public VelocityComponent
    {
    public:
        ImageComponent() = default;
        ~ImageComponent() override = default;

        void parse (const juce::XmlElement* element,
                    LayoutContext& context,
                    juce::Component& parent) override
        {
            juce::ignoreUnused (context);

            const int defaultSize = element->getIntAttribute ("size", 32);
            const int width = element->getIntAttribute ("width", defaultSize);
            const int height = element->getIntAttribute ("height", defaultSize);

            if (! context.useFlexLayout)
                imageView.setBounds (XmlHelpers::parseBounds (element, { 0, 0, width, height }));
            else
                imageView.setSize (width, height);

            const juce::String src = element->getStringAttribute ("src", "logo.png");
            imageView.setDrawable (MediaResources::loadDrawable (src));

            if (element->hasAttribute ("id"))
                imageView.setComponentID (element->getStringAttribute ("id"));

            parent.addAndMakeVisible (imageView);
        }

        juce::Component* getJuceComponent() override { return &imageView; }

    private:
        class DrawableView final : public juce::Component
        {
        public:
            void setDrawable (std::unique_ptr<juce::Drawable> drawableIn)
            {
                drawable = std::move (drawableIn);
                repaint();
            }

            void paint (juce::Graphics& g) override
            {
                if (drawable != nullptr)
                {
                    drawable->drawWithin (g,
                                          getLocalBounds().toFloat(),
                                          juce::RectanglePlacement::centred,
                                          1.0f);
                }
            }

        private:
            std::unique_ptr<juce::Drawable> drawable;
        };

        DrawableView imageView;
    };

}
