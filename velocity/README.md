# velocity

XML layout engine: parse `layout.xml`, build JUCE components, bind APVTS, theme, load media, scale on resize, debug hot-reload.

You normally **do not edit this** when building a plugin. For extra widgets, wrap JUCE in `plugin/src/main/cpp/components/` (`VELOCITY_COMPONENT`). DSP stays in `PluginProcessor`.

See the root `README.md`.
