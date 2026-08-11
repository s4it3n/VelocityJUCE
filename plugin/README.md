# plugin module

Your audio plugin — processor, UI layout, and custom XML components.

```
src/main/
├── velocity.properties          ← plugin manifest (name, bundle id, formats)
├── cpp/
│   ├── PluginProcessor.*        ← audio + editor entry
│   └── components/              ← custom XML widgets (one .cpp per widget)
└── res/
    ├── layout/
    │   └── layout.xml           ← UI layout
    └── media/                   ← PNG, SVG, etc. (embedded as BinaryData)
src/test/cpp/                    ← unit tests
```

## Custom XML component (3 steps)

1. Copy `cpp/components/StatusBadge.cpp` → `cpp/components/MyWidget.cpp`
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
