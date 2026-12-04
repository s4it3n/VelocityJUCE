#pragma once

#include <juce_core/juce_core.h>
#include "layout/VelocityComponent.h"
#include <map>
#include <functional>
#include <memory>

namespace vj {

    class ComponentFactory
    {
    public:
        using CreatorFunc = std::function<std::unique_ptr<VelocityComponent>()>;

        static ComponentFactory& getInstance()
        {
            static ComponentFactory instance;
            return instance;
        }

        void registerComponent (const juce::String& tagName, CreatorFunc creator)
        {
            registry[tagName] = creator;
        }

        template <typename T>
        void registerComponent (const juce::String& tagName)
        {
            registerComponent (tagName, []() { return std::make_unique<T>(); });
        }

        std::unique_ptr<VelocityComponent> createComponent (const juce::String& tagName) const
        {
            auto it = registry.find (tagName);
            if (it != registry.end())
                return it->second();

            return nullptr;
        }

        bool isRegistered (const juce::String& tagName) const
        {
            return registry.find (tagName) != registry.end();
        }

    private:
        ComponentFactory() = default;
        std::map<juce::String, CreatorFunc> registry;
    };

    template <typename T>
    struct ComponentRegistrar
    {
        explicit ComponentRegistrar (const juce::String& tagName)
        {
            ComponentFactory::getInstance().template registerComponent<T> (tagName);
        }
    };

}

#define VELOCITY_CONCAT_IMPL(a, b) a##b
#define VELOCITY_CONCAT(a, b) VELOCITY_CONCAT_IMPL(a, b)

/* The static registrar runs in every linked translation unit, including tests.
   juce_add_plugin still archives plugin sources and drops objects nothing
   references, so each VELOCITY_COMPONENT also emits vjKeepComponent_<Class>.
   The generated registry calls those, which keeps each component source in the plugin. */
#define REGISTER_VELOCITY_COMPONENT(ClassType, TagName) \
    static const vj::ComponentRegistrar<ClassType> VELOCITY_CONCAT(vjRegistrar_, ClassType) { TagName }; \
    extern "C" void VELOCITY_CONCAT(vjKeepComponent_, ClassType)(); \
    extern "C" void VELOCITY_CONCAT(vjKeepComponent_, ClassType)() \
    { \
        vj::ComponentFactory::getInstance().registerComponent<ClassType> (TagName); \
    }

namespace vj
{
    /** Registers every VELOCITY_COMPONENT in plugin/src/main/cpp/components. */
    void registerPluginComponents();
}
