# velocity

Framework engine — not the plugin you ship.

- XML layout factory, theme, media, resize reflow, debug hot-reload
- Built-in XML widgets in `layout/` (`Panel`, `Button`, `ToggleButton`, `Switch`, `Knob`, …)
- `VelocityEditor` / `VelocityLayout`
- `VelocityProcessor`: default JUCE `AudioProcessor` boilerplate (buses, APVTS, state, `processBlock`). Plugin authors subclass this and keep every JUCE override.
- Debug-only layout and media hot-reload (compiled out of Release)
- Melatonin Inspector is Debug-only. `VelocityEditor` injects `DebugChromeBar` in Standalone Debug (framework-owned, not layout.xml). Cmd/Ctrl+I opens Inspector. Hosted formats never create that bar.

You normally **do not edit this** when building a single plugin product. When the framework is missing a general-purpose control, add it here, register it, and document it. For plugin-only widgets, wrap JUCE in `plugin/src/main/cpp/components/` (`VELOCITY_COMPONENT` / `vj::Widget<T>`). DSP stays in `PluginProcessor`.

Goals and constraints: root [`OBJECTIVES.md`](../OBJECTIVES.md). Usage contract: root `README.md`.
