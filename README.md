# VelocityJUCE

A **modern JUCE plugin template**. XML layouts (Android-style resources) for the editor, full JUCE for DSP and anything XML cannot express. Velocity sits on JUCE — it does not replace it.

Version **0.1.0-beta**.

## Why

- **Same power as JUCE.** Raw `AudioProcessor`, `juce_dsp`, any `juce::Component`, Melatonin Inspector, Standalone + VST3.
- **Lower learning curve.** `plugin/src/main/res/layout`, `media`, `cpp`, `velocity.properties`.
- **XML is the default UI path; C++ is the logic path.** Bind with `parameterId`. Drop to a custom component when you need a JUCE widget Velocity does not ship yet.
- **Easy to monitor.** Debug: save `layout.xml` or files in `res/media/` and the running editor reloads. Invalid XML shows a banner. **Ctrl+I** opens Inspector.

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

**When XML is not enough:** add `plugin/src/main/cpp/components/YourWidget.cpp`, wrap any JUCE component, `VELOCITY_COMPONENT (YourWidget, "YourWidget")`. See `LevelMeter.cpp`.

## Build

```bash
cmake -B cmake-build-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build cmake-build-debug --target VelocityJUCE_Standalone
ctest --test-dir cmake-build-debug --output-on-failure
```

**Standalone (Windows):** `cmake-build-debug/VelocityJUCE_artefacts/Debug/Standalone/VelocityJUCE.exe`

Reload CMake after changing `velocity.properties`. Mark `.pamplejuce` and the build dir **Excluded** in CLion.

## Inspector

- `inspect="true"` on `<Window>` (sample debug UI)
- **Ctrl+I** / **Cmd+I**
- Extra buttons: `findComponentById()` in `PluginProcessor.cpp` (re-wired on `onLayoutReloaded`)

## What's on GitHub

Committed: `plugin/`, `velocity/`, `cmake/`, `CMakeLists.txt`, `VERSION`, `README.md`, `.github/workflows/`

Not committed: `.pamplejuce/`, build dirs, IDE folders
