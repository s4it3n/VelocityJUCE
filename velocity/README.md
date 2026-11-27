# velocity

Framework engine — not the plugin you ship.

- XML layout factory, theme, media, resize reflow, debug hot-reload
- `VelocityEditor` / `VelocityLayout`
- `VelocityProcessor`: default JUCE `AudioProcessor` boilerplate (buses, APVTS, state, `processBlock`). Plugin authors subclass this and keep every JUCE override.
- Debug-only **Edit layout** overlay (`DebugLayoutChrome.h`, compiled out of Release)

You normally **do not edit this** when building a plugin. For extra widgets, wrap JUCE in `plugin/src/main/cpp/components/` (`VELOCITY_COMPONENT` / `vj::Widget<T>`). DSP stays in `PluginProcessor`.

Goals and constraints: root [`OBJECTIVES.md`](../OBJECTIVES.md). Usage contract: root `README.md`.
