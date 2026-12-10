# VelocityJUCE

A **modern plugin framework on JUCE** (Pamplejuce scaffold). Inspired by modern app frameworks (Android Studio–style layout/resources), it aims to be the **industry-standard** path to ship audio plugins: write UI in XML, cut JUCE clutter, keep full JUCE performance and reach.

Version **0.1.0-beta**. Charter: [`OBJECTIVES.md`](OBJECTIVES.md).

## Why

- **Same power as JUCE.** `PluginProcessor` is still a `juce::AudioProcessor`. Override any JUCE method. Use `juce_dsp`, any `juce::Component`, Melatonin Inspector, Standalone + VST3 on macOS and Windows.
- **Same speed as JUCE.** No extra audio graph or copies. `prepare` / `processAudio` is your DSP.
- **Lower learning curve.** `plugin/src/main/res/layout`, `media`, `cpp`, `velocity.properties`. Boilerplate lives in `velocity/` (`vj::VelocityProcessor`, editor, XML factory).
- **XML is the default UI path; C++ is the logic path.** Bind with `parameterId`. Wrap any JUCE widget with `vj::Widget<T>` when a tag does not exist yet — then prefer promoting useful widgets into the built-in catalog.
- **Easy to monitor.** Standalone Debug injects a framework programmer bar (logo, LIVE, Inspector) from `velocity/` — not from `layout.xml`, so deleting XML chrome cannot remove it. Hot-reload + **Ctrl+I** stay Debug-only. VST3/CLAP never show that bar.

## What gets installed from outside

Nothing extra is in git. On **first CMake configure**:

| Source | Destination | What you get |
|--------|-------------|--------------|
| [Pamplejuce](https://github.com/sudara/pamplejuce) pinned commit in `cmake/FetchPamplejuce.cmake` | `.pamplejuce/` | JUCE 9.0.1, CLAP extensions, Melatonin Inspector |
| Catch2 3.8.1 via CPM | CMake `_deps` | Tests |

Needs Git, CMake 3.25+, C++20, and network for that first configure. Later configures reuse `.pamplejuce/`.

That pin does not follow JUCE upstream. A newer JUCE is a new `PAMPLEJUCE_GIT_REF`, a deleted `.pamplejuce/`, and a rebuild.

## Layout mapping

| Concept | Location |
|---------|----------|
| Plugin (you edit) | `plugin/` |
| Engine | `velocity/` |
| Manifest | `plugin/src/main/velocity.properties` (name, formats, `pluginType`, MIDI, categories) |
| Layout | `plugin/src/main/res/layout/layout.xml` |
| Images | `plugin/src/main/res/media/` |
| DSP / APVTS / callbacks | `plugin/src/main/cpp/PluginProcessor.*` |
| Custom XML widgets | `plugin/src/main/cpp/components/` |
| Built-in XML widgets | `velocity/layout/` |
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

**Resize:** XML `width`/`height` on `<Window>` is the **design size** applied to the plugin editor (hosts use this). `resizable="true"` (default) lets the user drag the window; `resizable="false"` locks to the design size. Top-level widgets scale with the editor; flex panels reflow. Absolute `x,y,width,height` inside a non-flex panel stay in that panel’s local coordinates (not scaled again).

**Debug vs release**

- **Debug:** layout and `res/media/` load from disk (~2 Hz). Edit XML or swap a PNG, see the UI update. Parse errors stay on screen; the previous layout is kept.
- **Release:** layout and media come from `BinaryData`. Changing files requires a rebuild.

**Window / taskbar icon:** `logo.png` → `icon.ico` at build time. Rebuild after changing the PNG. Windows may cache a pinned taskbar icon.

## XML catalog

Root:

```xml
<Window width="960" height="600" background="1e1f22">
    <Theme background="1e1f22" panel="2b2d30" border="393b40" primary="3574f0" text="dfe1e5" cornerRadius="6"/>
    <Layout>
        ...
    </Layout>
</Window>
```

| Tag | Role |
|-----|------|
| `Window` | Root. `width`, `height`, `background`, `resizable` / `resize` (`true`/`false`), `inspect` |
| `Theme` | `background`, `panel`, `border`, `primary`, `text`, `cornerRadius` |
| `Layout` | Child container of `Window` |
| `Panel` / `FlexPanel` / `Box` / `Group` | Group + chrome. `title`, `background`, `border`, `id` |
| `Label` / `Text` | `text`, `fontSize`, `color`, `align` |
| `Image` / `Logo` | `src` (file in `res/media/`), `width`, `height` |
| `Button` | Text button. `text`, `toggle`, `parameterId` |
| `ToggleButton` | Checkbox-style toggle. `text`, `parameterId` |
| `Switch` / `ToggleSwitch` | Pill track + knob switch. Optional `text`, `parameterId` |
| `Knob` / `Slider` | `label`, `style` (`rotary`, `linear_h`, `linear_v`), `textBox`, `parameterId` |
| `ComboBox` / `Dropdown` | `options` (comma-separated), `parameterId` |

**Common attributes:** `id`, `x`, `y`, `width`, `height`, `parameterId`, `debugOnly`.

**`debugOnly="true"`:** optional attribute for product XML you want only in Standalone Debug. Omitted in VST3/CLAP and Release. The framework programmer bar itself is **not** XML — `VelocityEditor` adds `DebugChromeBar` when `includesDebugChrome()` is true.

**Flex:** `layout="flex"` on `Panel` or use `<FlexPanel>`. Container: `flexDirection` (`row`/`column`), `justifyContent`, `alignItems`, `padding`, `gap`. Child: `flexGrow`. `width`/`height` on a flex child are min sizes.

**Reference plugin (`PluginProcessor`):** oversampled saturator into a resonant TPT filter. Parameters: `drive`, `clipMode` (Soft, Hard, Fold), `cutoff`, `resonance`, `filterType` (Lowpass, Bandpass, Highpass, Notch), `mix`, `gain`, `bypass`. The sample window is 960×600. `<FilterCurve>` draws the response. `<LevelMeter>` reads a peak atomic. Standalone Debug gets the engine programmer bar automatically.

**When XML is not enough:** add a built-in in `velocity/layout/` (and register it in `velocity.cpp`) when the control belongs in the framework. For plugin-only widgets, add `plugin/src/main/cpp/components/YourWidget.cpp`, subclass `vj::Widget<YourJuceComponent>`, implement `setup()`, then `VELOCITY_COMPONENT (YourWidget, "YourWidget")`. See `LevelMeter.cpp`.

**Processor:** subclass `vj::VelocityProcessor` (in `velocity/VelocityProcessor.h`) and implement `prepare` / `processAudio`. JUCE boilerplate is the base class; you still override any `juce::AudioProcessor` method when you need the full surface.

## Build

```bash
cmake -B cmake-build-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build cmake-build-debug --target VelocityJUCE_Standalone
ctest --test-dir cmake-build-debug --output-on-failure
```

**Standalone (Windows):** `cmake-build-debug/VelocityJUCE_artefacts/Debug/Standalone/VelocityJUCE.exe`

Reload / reconfigure CMake after changing `velocity.properties`. Mark `.pamplejuce` and the build dir **Excluded** in CLion.

### Manifest (`velocity.properties`)

Android-style product settings — edit here instead of CMake:

| Key | Role |
|-----|------|
| `pluginName` / `productName` / `companyName` / `bundleId` | Identity |
| `manufacturerCode` / `pluginCode` | Four-char JUCE codes |
| `formats` | Space-separated: `Standalone` `VST3` (optional `AU` `AUv3` …) |
| `pluginType` | `effect` (default FX), `instrument`, or `midiEffect` |
| `midiInput` / `midiOutput` | `true`/`false`, or blank for `pluginType` defaults |
| `editorWantsKeyboardFocus` | Host keyboard focus flag |
| `vst3Category` / `clapFeatures` | Optional overrides (blank = derived from `pluginType`) |

GitHub Actions builds and tests Debug on **macOS** and **Windows**. Formats come from `velocity.properties`.

## Inspector

Debug hot-reload watches `layout.xml` and `res/media/`. Release builds do not. The programmer bar is owned by `VelocityEditor` / `DebugChromeBar` in Standalone Debug; VST3/CLAP never create it. Inspector is wired by the editor itself.

- `inspect="true"` on `<Window>` (optional; the sample leaves it off)
- **Ctrl+I** / **Cmd+I** (Standalone Debug)

## What's on GitHub

Committed: `plugin/`, `velocity/`, `cmake/`, `CMakeLists.txt`, `VERSION.txt`, `README.md`, `OBJECTIVES.md`, `AGENTS.md`, `.github/workflows/`

Not committed: `.pamplejuce/`, build dirs, IDE folders
