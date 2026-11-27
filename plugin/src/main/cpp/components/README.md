# Custom XML components

Each widget is **one `.cpp` file** in this folder. CMake picks them up automatically.

This is the JUCE escape hatch: wrap **any** `juce::Component` (Slider, OpenGL, your own paint) and expose it as an XML tag. You do not edit `velocity/` for that.

## Quick start

1. Duplicate `StatusBadge.cpp` or `LevelMeter.cpp`
2. Change the class name and `VELOCITY_COMPONENT` tag at the bottom
3. Add your tag to `../../res/layout/layout.xml`

`LevelMeter.cpp` wraps a raw `juce::Slider` (linear bar) and binds `parameterId` — same pattern as a built-in, but you own the JUCE widget.

## Minimal template

```cpp
#include <velocity/velocity.h>

class MyWidget final : public vj::VelocityComponent
{
public:
    void parse (const juce::XmlElement* element,
                vj::LayoutContext& context,
                juce::Component& parent) override
    {
        juce::ignoreUnused (context);

        if (! context.useFlexLayout)
            view.setBounds (vj::XmlHelpers::parseBounds (element, { 0, 0, 100, 30 }));

        if (element->hasAttribute ("id"))
            view.setComponentID (element->getStringAttribute ("id"));

        parent.addAndMakeVisible (view);
    }

    juce::Component* getJuceComponent() override { return &view; }

private:
    juce::Component view;
};

VELOCITY_COMPONENT (MyWidget, "MyWidget")
```

Wire clicks in `PluginProcessor::createEditor()` with `findComponentById()` and `editor->onLayoutReloaded` so hot-reload keeps callbacks.

## XML attributes

- `x`, `y`, `width`, `height` — absolute bounds (ignored for flex children except as min size)
- `id` — `layout.findComponentById("myId")`
- `parameterId` — APVTS attachment (use `context.attachments.attachSlider/Button/ComboBox`)
- `flexGrow` — when parent is `layout="flex"` / `<FlexPanel>`

Built-in tags: `Panel`, `FlexPanel`, `Label`, `Button`, `Knob`, `ComboBox`, `Image`.
