#include "velocity.h"

namespace vj
{
    void registerBuiltinComponents()
    {
        auto& factory = ComponentFactory::getInstance();

        factory.registerComponent<PanelComponent> ("Panel");
        factory.registerComponent<PanelComponent> ("Box");
        factory.registerComponent<PanelComponent> ("Group");
        factory.registerComponent<PanelComponent> ("FlexPanel");

        factory.registerComponent<LabelComponent> ("Label");
        factory.registerComponent<LabelComponent> ("Text");

        factory.registerComponent<ImageComponent> ("Image");
        factory.registerComponent<ImageComponent> ("Logo");

        factory.registerComponent<ButtonComponent> ("Button");
        factory.registerComponent<ButtonComponent> ("ToggleButton");

        factory.registerComponent<SwitchComponent> ("Switch");
        factory.registerComponent<SwitchComponent> ("ToggleSwitch");

        factory.registerComponent<KnobComponent> ("Knob");
        factory.registerComponent<KnobComponent> ("Slider");

        factory.registerComponent<ComboBoxComponent> ("ComboBox");
        factory.registerComponent<ComboBoxComponent> ("Dropdown");
    }

    void ensureBuiltinComponentsRegistered()
    {
        static bool registered = false;

        if (! registered)
        {
            registerBuiltinComponents();
            registered = true;
        }
    }
}
