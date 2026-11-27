# VelocityJUCE objectives

VelocityJUCE is a **plugin framework built on JUCE**, not a fork and not a replacement. The long-term goal is an **industry-standard way to ship audio plugins**: as capable as raw JUCE, much simpler to start and iterate.

## Principles

1. **JUCE completeness.** Every JUCE API remains available. `PluginProcessor` is a `juce::AudioProcessor`. Custom widgets wrap any `juce::Component`. You drop to C++ the moment XML is not enough.

2. **JUCE speed.** The audio path is JUCE. Velocity does not add a second DSP graph, extra buffer copies, or a VM. `prepare` / `processAudio` call `juce::dsp` the same way a hand-written processor would.

3. **Modern framework shape.** Separate engine (`velocity/`) from product (`plugin/`). Declarative UI (`layout.xml`), convention for resources (`res/layout`, `res/media`), boilerplate in the framework, plugin code for *your* parameters, DSP, and widgets.

4. **Intuitive by default.** Android-style resources, `parameterId` bindings, flex layout, a Debug **Edit layout** switch, XML/media hot-reload. Shipping builds compile the debug chrome out.

5. **You edit the plugin, not the engine.** Framework defaults live in `velocity/` (`VelocityProcessor`, layout factory, editor). Plugin authors subclass and override; they do not have to rewrite JUCE ceremony.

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
