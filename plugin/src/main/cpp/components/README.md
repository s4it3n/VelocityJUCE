# Custom XML components

Each widget is **one `.cpp` file** in this folder. CMake picks them up automatically.

## Quick start

1. Duplicate `StatusBadge.cpp`
2. Change the class name and `VELOCITY_COMPONENT` tag at the bottom
3. Add your tag to `../../res/layout/layout.xml`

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

        parent.addAndMakeVisible (view);
    }

    juce::Component* getJuceComponent() override { return &view; }

private:
    juce::Component view;
};

VELOCITY_COMPONENT (MyWidget, "MyWidget")
```

## XML attributes

Use standard attributes on any tag:

- `x`, `y`, `width`, `height` — bounds
- `id` — find later via `layout.findComponentById("myId")`
- `parameterId` — auto-wire to APVTS (Knob, Button, ComboBox built-ins)

Built-in tags: `Panel`, `FlexPanel`, `Label`, `Button`, `Knob`, `ComboBox`, `Image` (see `velocity/`).
