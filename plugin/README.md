# plugin module

Your audio plugin — processor, UI layout, and custom XML components.

```
src/main/
├── velocity.properties          ← plugin manifest (name, bundle id, formats)
├── cpp/
│   ├── PluginProcessor.*        ← audio + editor entry (full JUCE)
│   └── components/              ← custom XML widgets wrapping any JUCE Component
└── res/
    ├── layout/
    │   └── layout.xml           ← UI layout
    └── media/                   ← PNG, SVG, etc. (disk in debug, BinaryData in release)
src/test/cpp/                    ← unit tests
```

XML is the default UI path. DSP lives in `PluginProcessor` (`vj::VelocityProcessor` + `prepare` / `processAudio`). Connect with `parameterId`, or `id` + `findComponentById()`. The processor is still full JUCE: override any `juce::AudioProcessor` method when the defaults are not enough. Framework goals: [`OBJECTIVES.md`](../OBJECTIVES.md).

If a control is not a built-in tag, wrap the JUCE widget in `cpp/components/` — see `LevelMeter.cpp`.

## Custom XML component (3 steps)

1. Copy `cpp/components/StatusBadge.cpp` or `cpp/components/LevelMeter.cpp`
2. Rename the class and add one line at the bottom:

```cpp
VELOCITY_COMPONENT (MyWidget, "MyWidget")
```

3. Use in `res/layout/layout.xml`:

```xml
<MyWidget x="10" y="10" width="80" height="24" />
```

Rebuild — no CMake changes needed. Every `.cpp` in `components/` is picked up automatically.

See also `cpp/components/README.md`.
