# VelocityJUCE

Declarative XML UI framework for JUCE audio plugins. This repo is both the **framework** (`velocity/`) and a **sample plugin** (`plugin/`) that uses it.

You describe the editor in `layout.xml`. The processor still owns audio, parameters, and DSP. Built with **CMake**.

## What it is

VelocityJUCE is a small layer on top of JUCE:

1. Parse `plugin/src/main/res/layout/layout.xml`
2. Instantiate built-in or custom widgets (`Panel`, `Knob`, `Button`, …)
3. Bind widgets to `AudioProcessorValueTreeState` via `parameterId`
4. Theme the editor from a `<Theme>` element
5. Embed images/XML from `plugin/src/main/res/` as JUCE `BinaryData`

The sample plugin is a stereo effect (gain + filter) with a standalone and VST3 target. Identity lives in `plugin/src/main/velocity.properties`.

## What gets installed from outside

Nothing is vendored in git except this repo. On **first CMake configure**, two downloads happen:

| Source | Destination | What you get |
|--------|-------------|--------------|
| Clone of [Pamplejuce](https://github.com/sudara/pamplejuce) (`main`) | `.pamplejuce/` | [JUCE](https://github.com/juce-framework/JUCE), [CLAP extensions](https://github.com/free-audio/clap-juce-extensions), [Melatonin Inspector](https://github.com/sudara/melatonin_inspector) |
| [Catch2 3.8.1](https://github.com/catchorg/Catch2) via CPM | CMake cache / `_deps` | Unit-test runner |

Requires **Git**, **CMake 3.25+**, and a C++20 compiler (MSVC, Clang, or GCC). An internet connection is needed for that first configure.

`.pamplejuce/` is gitignored. You do not commit or edit it.

## Layout mapping

| Concept | Location |
|---------|----------|
| Plugin | `plugin/` |
| Framework | `velocity/` |
| Manifest | `plugin/src/main/velocity.properties` |
| Layout | `plugin/src/main/res/layout/layout.xml` |
| Images | `plugin/src/main/res/media/` (e.g. `logo.png`) |
| DSP / editor wiring | `plugin/src/main/cpp/` |
| Custom XML widgets | `plugin/src/main/cpp/components/` |
| Tests | `plugin/src/test/cpp/` |
| Build glue | `cmake/` |

**Hidden / generated:** `.pamplejuce/`, `cmake-build-debug/` (or `build/`)

## How it works

```
layout.xml  ──►  VelocityLayout  ──►  JUCE components
                      │
                      ├── Theme  →  VelocityLookAndFeel
                      ├── parameterId  →  AttachmentPool / APVTS
                      └── src="logo.png"  →  MediaResources
```

**Debug vs release media**

- **Debug:** `layout.xml` and `logo.png` are polled from disk (~2 Hz). Edit the XML or swap the PNG and the running standalone updates without a rebuild.
- **Release:** layout and media come from compiled `BinaryData`. Changing files requires a rebuild.

**Window / taskbar icon:** `logo.png` is also converted to `icon.ico` at build time (`ICON_BIG` / `ICON_SMALL`). After replacing the PNG, rebuild (reload CMake if the icon still looks stale). Windows may cache a pinned taskbar icon until you unpin and pin again.

## Layout XML

Root:

```xml
<Window width="800" height="540" background="1e1f22" inspect="true">
    <Theme background="1e1f22" cornerRadius="6" primary="3574f0" text="dfe1e5"/>
    <Layout>
        ...
    </Layout>
</Window>
```

Built-in tags: `Window`, `Theme`, `Layout`, `Panel`, `FlexPanel`, `Label`, `Button`, `Knob`, `ComboBox`, `Image`.

Common attributes: `id`, `x`, `y`, `width`, `height`, `parameterId`.

Flex: `<Panel layout="flex">` or `<FlexPanel>` with `flexDirection`, `justifyContent`, `alignItems`, `padding`, `gap`, `flexGrow`.

Parameters in the sample plugin: `gain`, `cutoff`, `resonance`, `bypass`, `filterType`.

## Build

Open the **repo root** in CLion (or any CMake IDE). Default dir: `cmake-build-debug`.

```bash
cmake -B cmake-build-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build cmake-build-debug --target VelocityJUCE_Standalone
ctest --test-dir cmake-build-debug --output-on-failure
```

**Standalone (Windows):** `cmake-build-debug/VelocityJUCE_artefacts/Debug/Standalone/VelocityJUCE.exe`

Formats are set in `velocity.properties` (`Standalone VST3` by default). After changing that file or `CMakeLists.txt`, reload CMake.

VST3 is copied after build when `COPY_PLUGIN_AFTER_BUILD` is on (typical host folder: `C:\Program Files\Common Files\VST3` on Windows).

### Hide noise in CLion

Mark as **Excluded**: `.pamplejuce`, `cmake-build-debug`.

## Where to edit

| Task | Location |
|------|----------|
| UI | `plugin/src/main/res/layout/layout.xml` |
| Audio / DSP | `plugin/src/main/cpp/PluginProcessor.*` |
| Custom widget | `plugin/src/main/cpp/components/*.cpp` |
| Logo | `plugin/src/main/res/media/logo.png` |
| Plugin name / IDs / formats | `plugin/src/main/velocity.properties` |
| Framework internals | `velocity/` |

## Custom component

No CMake edits. Copy `plugin/src/main/cpp/components/StatusBadge.cpp`, rename the class, and register:

```cpp
VELOCITY_COMPONENT (MyWidget, "MyWidget")
```

Use `<MyWidget … />` in `layout.xml`. See `plugin/README.md`.

## Inspector (debug)

- `inspect="true"` on `<Window>` opens [Melatonin Inspector](https://github.com/sudara/melatonin_inspector)
- **Ctrl+I** / **Cmd+I** at runtime
- Wire extra buttons with `findComponentById()` (see `PluginProcessor.cpp`)

## What's on GitHub

Committed: `plugin/`, `velocity/`, `cmake/`, `CMakeLists.txt`, `VERSION`, `README.md`, `.github/workflows/`

Not committed: `.pamplejuce/`, build directories, IDE folders
