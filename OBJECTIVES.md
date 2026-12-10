# VelocityJUCE objectives

VelocityJUCE is a **plugin framework built on JUCE** (via Pamplejuce), not a fork and not a replacement.

The long-term goal is the **industry-standard way to ship audio plugins**: structure inspired by modern frameworks (Android Studio–style resources and module boundaries), **XML for UI**, and none of the unnecessary JUCE ceremony — **without** giving up JUCE’s performance or possibilities.

Shipping targets are **macOS** and **Windows** (Standalone and VST3). GitHub Actions checks those two. JUCE stays on the pinned Pamplejuce commit until that pin is bumped by hand.

## Principles

1. **JUCE completeness.** Every JUCE API remains available. `PluginProcessor` is a `juce::AudioProcessor`. Custom widgets wrap any `juce::Component`. You drop to C++ the moment XML is not enough.

2. **JUCE speed.** The audio path is JUCE. Velocity does not add a second DSP graph, extra buffer copies, or a VM. `prepare` / `processAudio` call `juce::dsp` the same way a hand-written processor would.

3. **Modern framework shape.** Separate engine (`velocity/`) from product (`plugin/`). Declarative UI (`layout.xml`), Android-style manifest (`velocity.properties` for type/formats/MIDI — not buried in CMake), convention for resources (`res/layout`, `res/media`), boilerplate in the framework, plugin code for *your* parameters, DSP, and widgets.

4. **Intuitive by default.** Android-style resources, `parameterId` bindings, flex layout, engine programmer bar in Standalone Debug (`DebugChromeBar`, not product XML), XML/media hot-reload. Hosted VST3/CLAP and Release never show that bar.

5. **You edit the plugin, not the engine.** Framework defaults live in `velocity/` (`VelocityProcessor`, layout factory, editor). Plugin authors subclass and override; they do not have to rewrite JUCE ceremony.

6. **Growing XML catalog.** Built-in tags live in `velocity/layout/`. When a control is missing, add it to the engine (or a plugin `components/` escape hatch) and document it in `README.md`. Keep expanding the catalog while shipping the reference plugin.

7. **Professional GitHub history.** Commits and pushes follow framework-product hygiene: Conventional Commits with module scopes, engine (`velocity/`, `cmake/`) and product (`plugin/`) changes in separate commits when the split is clean, docs in their own commits when they are not tied to one feature, and verify Standalone + Tests before push. History should read like a maintained framework, not a dump of WIP.

## Non-goals

- Hiding or wrapping away JUCE so it cannot be reached
- A slower “easy mode” that you outgrow and throw away
- Requiring XML for DSP or for custom UI that already exists as JUCE components

## Where to work

| You are… | Open |
|----------|------|
| Writing a plugin | `plugin/` |
| Changing the framework | `velocity/`, `cmake/` |
| Reading the contract | root `README.md`, this file |
