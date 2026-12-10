# VelocityJUCE

VelocityJUCE is a plugin framework on JUCE (Pamplejuce + Melatonin Inspector). It is not a fork and not a replacement. Goal: industry-standard plugin shipping with Android-style project shape, XML UI, and less JUCE clutter — same performance and possibilities. Charter: `OBJECTIVES.md`. Contract: `README.md`.

## Module Boundaries (`velocity/` vs `plugin/`)

Engine code lives in `velocity/`. Product code lives in `plugin/`. Never leak plugin-specific logic into `velocity/`.

- **Engine (`velocity/`):** `VelocityProcessor`, `VelocityLayout`, `VelocityEditor`, `VelocityLookAndFeel`, `AttachmentPool`, `MediaResources`, hot-reload, built-in XML widgets in `layout/`. Framework changes also belong in `cmake/`.
- **Product (`plugin/`):** `PluginProcessor.*`, `res/layout/layout.xml`, `res/media/`, `cpp/components/`, `velocity.properties` (identity, `pluginType`, MIDI, formats, categories — not CMake), tests in `src/test/cpp/`.

Plugin authors subclass and override. They do not rewrite JUCE ceremony that already lives in the engine.

## Design Principles

VelocityJUCE sits on JUCE. Never add a second DSP graph, extra buffer copies, or hide native JUCE APIs. `PluginProcessor` stays a `juce::AudioProcessor`. `prepare` and `processAudio` are the audio path; they call `juce::dsp` the same way a hand-written processor would. XML is the default UI. C++ is the DSP path and the escape hatch when a tag does not exist yet.

When a useful control is missing from the XML catalog, add it under `velocity/layout/`, register it in `velocity.cpp`, document it in `README.md`, and cover it with a Catch2 test. Prefer growing the framework over one-off plugin hacks when the widget is general.

When verifying JUCE or Catch2 APIs, use Context7 (`use context7`).

## Real-Time Audio Thread Rules

Inside `processAudio` and any function called from it:

- Zero heap allocations (`new`, `malloc`, `std::vector` growth, `juce::String`).
- Zero locks (`std::mutex`, `CriticalSection`).
- Zero disk or UI calls.

Use `std::atomic` (including `apvts.getRawParameterValue(...)->load()`) or a lock-free FIFO (`juce::AbstractFifo`) to move data between the UI and the audio thread. Layout parsing, attachments, logging, and file loads stay on the message thread.

## UI, Hot-Reload & Release Parity

- XML attributes (`parameterId`, `id`, flex attributes, `<Theme>`, `debugOnly`, `Window` `resizable`/`resize`) must stay consistent across `VelocityLayout`, `AttachmentPool`, and `README.md`.
- Anything loaded from disk in Debug (`layout.xml`, `res/media/`, the XML error banner) must have clean parity with `BinaryData` in Release (`#if JUCE_DEBUG` / `NDEBUG`). Nodes with `debugOnly="true"` show only when `includeDebugChrome` is set; VST3/CLAP skip them. The Standalone Debug programmer bar is engine-owned (`velocity/layout/DebugChromeBar.h` via `VelocityEditor`) — keep it out of `layout.xml`. Melatonin / hot-reload stay `#if JUCE_DEBUG`.
- Built-in tags (`Button`, `ToggleButton`, `Switch`, …) live in `velocity/layout/` and are registered in `velocity.cpp`. Keep `README.md` catalog rows in sync.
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

GitHub Actions (`.github/workflows/build.yml`) builds and tests on macOS and Windows. Shipping formats are Standalone and VST3. Do not put Ubuntu back on that matrix.

Do not patch `.pamplejuce/`. It is a fetched dependency and is re-created on configure.

## Version Control & Commits

GitHub history is part of the framework product. Prefer a professional, reviewable trail over one large mixed commit.

Use Conventional Commits. The type is `feat`, `fix`, `refactor`, `test`, `docs`, or `chore`. An optional scope names the module, for example `fix(velocity):`, `feat(plugin):`, or `feat(cmake):`.

The subject is imperative, has no trailing period, and stays within 72 characters. The body is a short bullet list of what changed and why.

Split work when the boundaries are clean:

- Engine → `velocity/` (and shared engine tests)
- Build / manifest wiring → `cmake/` (and `velocity.properties` when the change is manifest-driven)
- Product / reference plugin → `plugin/`
- Charter / contracts alone → `docs` (`OBJECTIVES.md`, `README.md`, `AGENTS.md`, module READMEs)

Do not mix unrelated engine and product edits in one commit. Do not rewrite published history on `main` unless explicitly asked.

Run `cmake --build cmake-build-debug --target VelocityJUCE_Standalone`, `--target Tests`, and `ctest` before every commit (and before push). Push to `origin` only with a clean, verified history that matches this structure.
