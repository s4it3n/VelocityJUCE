# VelocityJUCE

VelocityJUCE is a plugin framework on JUCE (Pamplejuce + Melatonin Inspector). It is not a fork and not a replacement. Charter: `OBJECTIVES.md`. Contract: `README.md`.

## Module Boundaries (`velocity/` vs `plugin/`)

Engine code lives in `velocity/`. Product code lives in `plugin/`. Never leak plugin-specific logic into `velocity/`.

- **Engine (`velocity/`):** `VelocityProcessor`, `VelocityLayout`, `VelocityEditor`, `VelocityLookAndFeel`, `AttachmentPool`, `MediaResources`, hot-reload. Framework changes also belong in `cmake/`.
- **Product (`plugin/`):** `PluginProcessor.*`, `res/layout/layout.xml`, `res/media/`, `cpp/components/`, `velocity.properties`, tests in `src/test/cpp/`.

Plugin authors subclass and override. They do not rewrite JUCE ceremony that already lives in the engine.

## Design Principles

VelocityJUCE sits on JUCE. Never add a second DSP graph, extra buffer copies, or hide native JUCE APIs. `PluginProcessor` stays a `juce::AudioProcessor`. `prepare` and `processAudio` are the audio path; they call `juce::dsp` the same way a hand-written processor would. XML is the default UI. C++ is the DSP path and the escape hatch when a tag does not exist yet.

When verifying JUCE or Catch2 APIs, use Context7 (`use context7`).

## Real-Time Audio Thread Rules

Inside `processAudio` and any function called from it:

- Zero heap allocations (`new`, `malloc`, `std::vector` growth, `juce::String`).
- Zero locks (`std::mutex`, `CriticalSection`).
- Zero disk or UI calls.

Use `std::atomic` (including `apvts.getRawParameterValue(...)->load()`) or a lock-free FIFO (`juce::AbstractFifo`) to move data between the UI and the audio thread. Layout parsing, attachments, logging, and file loads stay on the message thread.

## UI, Hot-Reload & Release Parity

- XML attributes (`parameterId`, `id`, flex attributes, `<Theme>`) must stay consistent across `VelocityLayout`, `AttachmentPool`, and `README.md`.
- Anything loaded from disk in Debug (`layout.xml`, `res/media/`, the XML error banner) must have clean parity with `BinaryData` in Release (`#if JUCE_DEBUG` / `NDEBUG`). Debug chrome is compiled out of shipping builds. The Inspector control is the header button in `layout.xml`.
- Custom widgets in `plugin/src/main/cpp/components/` subclass `vj::Widget<T>` and register with `VELOCITY_COMPONENT(ClassName, "TagName")`. That macro emits a static `ComponentRegistrar` (so tests and direct links register) and `vjKeepComponent_<Class>()`, which the generated registry calls so the plugin archive keeps the `.cpp`. CMake picks up every `.cpp` in that folder.

## Build & Verification Workflow

Every C++ change must update `.h` and `.cpp` together, add or update Catch2 tests in `plugin/src/test/cpp/` (or engine tests), and pass:

```bash
cmake --build cmake-build-debug --target VelocityJUCE_Standalone
cmake --build cmake-build-debug --target Tests
ctest --test-dir cmake-build-debug --output-on-failure
```

On this machine `cmake` and `ctest` are not on `PATH`. Use CLion's copies:

- `/Applications/CLion.app/Contents/bin/cmake/mac/aarch64/bin/cmake`
- `/Applications/CLion.app/Contents/bin/cmake/mac/aarch64/bin/ctest`

Build `--target Tests` before `ctest`. Catch2's `PRE_TEST` discovery registers `Tests_NOT_BUILT` until that executable exists.

Do not patch `.pamplejuce/`. It is a fetched dependency and is re-created on configure.

## Version Control & Commits

Use Conventional Commits. The type is `feat`, `fix`, `refactor`, `test`, `docs`, or `chore`. An optional scope names the module, for example `fix(velocity):` or `feat(plugin):`.

The subject is imperative, has no trailing period, and stays within 72 characters. The body is a short bullet list of what changed and why.

Run `cmake --build cmake-build-debug --target VelocityJUCE_Standalone`, `--target Tests`, and `ctest` before every commit. Keep engine changes in `velocity/` and product changes in `plugin/` in separate commits when the split is clean.
