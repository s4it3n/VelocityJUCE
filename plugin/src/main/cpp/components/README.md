# Custom XML components

Each widget is **one `.cpp` file** in this folder. CMake picks them up automatically.

This is the JUCE escape hatch: wrap **any** `juce::Component` (Slider, OpenGL, your own paint) and expose it as an XML tag. You do not edit `velocity/` for that.

## Quick start

1. Duplicate `StatusBadge.cpp` or `LevelMeter.cpp`
2. Change the class name and `VELOCITY_COMPONENT` tag at the bottom
3. Add your tag to `../../res/layout/layout.xml`

`LevelMeter.cpp` wraps a raw `juce::Slider` (linear bar) and binds `parameterId` — same pattern as a built-in, but you own the JUCE widget.

## Minimal template

Drop a `.cpp` in this folder. CMake and `VELOCITY_COMPONENT` register it. `vj::Widget<T>` fills in bounds, `id`, `parameterId`, and `addAndMakeVisible`.

```cpp
#include <velocity/velocity.h>

class MyWidget final : public vj::Widget<juce::Slider>
{
protected:
    void setup (const juce::XmlElement&, vj::LayoutContext&) override
    {
        view.setSliderStyle (juce::Slider::LinearBar);
    }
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
