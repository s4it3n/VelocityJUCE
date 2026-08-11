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

#define REGISTER_VELOCITY_COMPONENT(ClassType, TagName) \
    static inline const vj::ComponentRegistrar<ClassType> VELOCITY_CONCAT(vj_reg_, __LINE__)(TagName);
