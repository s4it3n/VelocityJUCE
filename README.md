# VelocityJUCE

A **modern plugin framework on JUCE**. XML layouts (Android-style resources) for the editor, full JUCE for DSP and anything XML cannot express. Velocity sits on JUCE — it does not replace it, slow it down, or hide it.

Version **0.1.0-beta**. Charter: [`OBJECTIVES.md`](OBJECTIVES.md).

## Why

- **Same power as JUCE.** `PluginProcessor` is still a `juce::AudioProcessor`. Override any JUCE method. Use `juce_dsp`, any `juce::Component`, Melatonin Inspector, Standalone + VST3.
- **Same speed as JUCE.** No extra audio graph or copies. `prepare` / `processAudio` is your DSP.
- **Lower learning curve.** `plugin/src/main/res/layout`, `media`, `cpp`, `velocity.properties`. Boilerplate lives in `velocity/` (`vj::VelocityProcessor`, editor, XML factory).
- **XML is the default UI path; C++ is the logic path.** Bind with `parameterId`. Wrap any JUCE widget with `vj::Widget<T>` when a tag does not exist yet.
- **Easy to monitor.** Debug: **Edit layout** switch, save `layout.xml` or `res/media/` to live-reload, XML error banner, **Ctrl+I** Inspector. Debug chrome is compiled out of Release.

## What gets installed from outside

Nothing extra is in git. On **first CMake configure**:

| Source | Destination | What you get |
|--------|-------------|--------------|
| [Pamplejuce](https://github.com/sudara/pamplejuce) pinned commit in `cmake/FetchPamplejuce.cmake` | `.pamplejuce/` | JUCE, CLAP extensions, Melatonin Inspector |
| Catch2 3.8.1 via CPM | CMake `_deps` | Tests |

Needs Git, CMake 3.25+, C++20, and network for that first configure. Later configures reuse `.pamplejuce/`.

## Layout mapping

| Concept | Location |
|---------|----------|
| Plugin (you edit) | `plugin/` |
| Engine | `velocity/` |
| Manifest | `plugin/src/main/velocity.properties` |
| Layout | `plugin/src/main/res/layout/layout.xml` |
| Images | `plugin/src/main/res/media/` |
| DSP / APVTS / callbacks | `plugin/src/main/cpp/PluginProcessor.*` |
| Custom XML widgets | `plugin/src/main/cpp/components/` |
| Tests | `plugin/src/test/cpp/` |

**Hidden:** `.pamplejuce/`, `cmake-build-debug/` (or `build/`)

## How it works

```
layout.xml  ──►  VelocityLayout  ──►  JUCE components
                      │
                      ├── Theme  →  VelocityLookAndFeel
                      ├── parameterId  →  AttachmentPool / APVTS
                      └── src="…"  →  MediaResources
```

**Resize:** XML `width`/`height` on `<Window>` is the **design size**. Top-level widgets scale with the editor; flex panels reflow. Absolute `x,y,width,height` inside a non-flex panel stay in that panel’s local coordinates (not scaled again).

**Debug vs release**

- **Debug:** layout and `res/media/` load from disk (~2 Hz). Edit XML or swap a PNG, see the UI update. Parse errors stay on screen; the previous layout is kept.
- **Release:** layout and media come from `BinaryData`. Changing files requires a rebuild.

**Window / taskbar icon:** `logo.png` → `icon.ico` at build time. Rebuild after changing the PNG. Windows may cache a pinned taskbar icon.

## XML catalog

Root:

```xml
<Window width="800" height="540" background="1e1f22" inspect="true">
    <Theme background="1e1f22" panel="2b2d30" border="393b40" primary="3574f0" text="dfe1e5" cornerRadius="6"/>
    <Layout>
        ...
    </Layout>
</Window>
```

| Tag | Role |
|-----|------|
| `Window` | Root. `width`, `height`, `background`, `inspect` |
| `Theme` | `background`, `panel`, `border`, `primary`, `text`, `cornerRadius` |
| `Layout` | Child container of `Window` |
| `Panel` / `FlexPanel` / `Box` / `Group` | Group + chrome. `title`, `background`, `border`, `id` |
| `Label` / `Text` | `text`, `fontSize`, `color`, `align` |
| `Image` / `Logo` | `src` (file in `res/media/`), `width`, `height` |
| `Button` / `ToggleButton` | `text`, `toggle`, `parameterId` |
| `Knob` / `Slider` | `label`, `style` (`rotary`, `linear_h`, `linear_v`), `textBox`, `parameterId` |
| `ComboBox` / `Dropdown` | `options` (comma-separated), `parameterId` |

**Common attributes:** `id`, `x`, `y`, `width`, `height`, `parameterId`.

**Flex:** `layout="flex"` on `Panel` or use `<FlexPanel>`. Container: `flexDirection` (`row`/`column`), `justifyContent`, `alignItems`, `padding`, `gap`. Child: `flexGrow`. `width`/`height` on a flex child are min sizes.

**Sample parameters (C++, not XML):** `gain`, `cutoff`, `resonance`, `bypass`, `filterType`.

**When XML is not enough:** add `plugin/src/main/cpp/components/YourWidget.cpp`. CMake picks up every `.cpp` in that folder. Subclass `vj::Widget<YourJuceComponent>`, implement `setup()`, then `VELOCITY_COMPONENT (YourWidget, "YourWidget")`. See `LevelMeter.cpp`. You can still write a full `VelocityComponent` and use any JUCE API.

**Processor:** subclass `vj::VelocityProcessor` (in `velocity/VelocityProcessor.h`) and implement `prepare` / `processAudio`. JUCE boilerplate is the base class; you still override any `juce::AudioProcessor` method when you need the full surface.

## Build

```bash
cmake -B cmake-build-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build cmake-build-debug --target VelocityJUCE_Standalone
ctest --test-dir cmake-build-debug --output-on-failure
```

**Standalone (Windows):** `cmake-build-debug/VelocityJUCE_artefacts/Debug/Standalone/VelocityJUCE.exe`

Reload CMake after changing `velocity.properties`. Mark `.pamplejuce` and the build dir **Excluded** in CLion.

## Debug: Edit layout (not in shipping builds)

Debug builds show a floating **Edit layout** switch (gold outline, on/off thumb) over the top-right of the plugin. It is a separate overlay, not a layout widget, and cannot be moved or stretched. It is compiled out of Release.

- **Off (default):** use the plugin normally (knobs, buttons, menus). Melatonin selection/resize handles are hidden.
- **On:** parameter tweaking is blocked; Melatonin overlay move/resize handles are shown.

The plugin window stays resizable. Release/shipping builds have no overlay. Window resize still reflows the shipped UI.

## Inspector

- `inspect="true"` on `<Window>` (sample debug UI)
- **Ctrl+I** / **Cmd+I**
- Extra buttons: `findComponentById()` in `PluginProcessor.cpp` (re-wired on `onLayoutReloaded`)

## What's on GitHub

Committed: `plugin/`, `velocity/`, `cmake/`, `CMakeLists.txt`, `VERSION.txt`, `README.md`, `OBJECTIVES.md`, `.github/workflows/`

Not committed: `.pamplejuce/`, build dirs, IDE folders
