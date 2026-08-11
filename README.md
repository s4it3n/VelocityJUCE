# VelocityJUCE

Declarative XML UI framework for JUCE audio plugins. Built with **CMake**.

[Pamplejuce](https://github.com/sudara/pamplejuce) (JUCE, Catch2, Melatonin Inspector, CLAP) auto-downloads to `.pamplejuce/` on first configure — you never commit or touch it.

## What you see (user-facing)

```
VelocityJUCE/
├── plugin/                 ← your VST/AU/Standalone plugin
├── velocity/               ← XML layout framework (rarely edit)
├── cmake/                  ← build glue (ignore)
├── CMakeLists.txt
└── VERSION
```

**Hidden / auto-generated:** `.pamplejuce/`, `cmake-build-debug/`

## Layout mapping (Android-inspired)

| Concept | VelocityJUCE |
|---------|--------------|
| Plugin | `plugin/` |
| Framework | `velocity/` |
| Manifest | `plugin/src/main/velocity.properties` |
| Layout resources | `plugin/src/main/res/layout/` |
| Images & graphics | `plugin/src/main/res/media/` |
| Source code | `plugin/src/main/cpp/` |
| Tests | `plugin/src/test/cpp/` |

## Build (CLion)

Open the repo root. Default build dir: `cmake-build-debug`.

```bash
cmake -B cmake-build-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build cmake-build-debug
ctest --test-dir cmake-build-debug --output-on-failure
```

**Standalone:** `cmake-build-debug/VelocityJUCE_artefacts/Debug/Standalone/VelocityJUCE.exe`

After changing `velocity.properties` or `CMakeLists.txt`, reload CMake (Tools → CMake → Reload CMake Project).

### Hide noise in CLion

Right-click → **Mark Directory as → Excluded**:

- `.pamplejuce`
- `cmake-build-debug`

## Where to edit

| Task | Location |
|------|----------|
| UI layout | `plugin/src/main/res/layout/layout.xml` |
| Audio/DSP | `plugin/src/main/cpp/PluginProcessor.*` |
| Custom widget | `plugin/src/main/cpp/components/*.cpp` |
| Plugin identity | `plugin/src/main/velocity.properties` |
| Framework internals | `velocity/` |

## Custom component (3 steps)

See `plugin/README.md` — copy `StatusBadge.cpp`, add `VELOCITY_COMPONENT`, use in XML. **No CMake edits.**

## Inspector

- `inspect="true"` on root `<Window>` in layout.xml
- **Ctrl+I** / **Cmd+I** at runtime
- Wire buttons via `findComponentById()` (see `PluginProcessor.cpp`)

## What's on GitHub

`plugin/`, `velocity/`, `cmake/`, `CMakeLists.txt`, `VERSION`, `README.md`, `.github/workflows/`

Not committed: `.pamplejuce/`, build dirs
