# Custom XML components

Each widget is **one `.cpp` file** in this folder. CMake picks them up automatically.

This is the JUCE escape hatch: wrap **any** `juce::Component` (Slider, OpenGL, your own paint) and expose it as an XML tag. You do not edit `velocity/` for that.

## Quick start

1. Duplicate `StatusBadge.cpp` or `LevelMeter.cpp`
2. Change the class name and `VELOCITY_COMPONENT` tag at the bottom
3. Add your tag to `../../res/layout/layout.xml`

`LevelMeter` is a peak bar: instant attack, ~120 dB/s release, 60 Hz UI. `PluginProcessor` accumulates block peaks; the meter `exchange`s them each tick so steady tones stay flat without a long hold. `setPeakSource` wires it again after hot-reload. `FilterCurve` paints the filter response from the cutoff, resonance, and type atomics. `StatusBadge` is the small labeled chip.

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

Built-in tags (engine): `Panel`, `FlexPanel`, `Label`, `Button`, `ToggleButton`, `Switch`, `Knob`, `ComboBox`, `Image`. Prefer adding general controls to `velocity/layout/` instead of this folder.
