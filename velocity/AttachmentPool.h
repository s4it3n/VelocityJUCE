#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <memory>
#include <vector>

namespace vj
{

    /** Owns APVTS control attachments for the lifetime of a layout load. */
    class AttachmentPool
    {
    public:
        AttachmentPool() = default;

        void clear() { attachments.clear(); }

        bool validateParameterId (juce::AudioProcessorValueTreeState& apvts,
                                  const juce::String& parameterId) const
        {
            if (parameterId.isEmpty())
                return false;

            if (apvts.getParameter (parameterId) != nullptr)
                return true;

            juce::Logger::writeToLog ("Velocity Warning: Unknown parameterId \"" + parameterId + "\"");
            return false;
        }

        void attachSlider (juce::AudioProcessorValueTreeState& apvts,
                           const juce::String& parameterId,
                           juce::Slider& slider)
        {
            if (! validateParameterId (apvts, parameterId))
                return;

            add (std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, parameterId, slider));
        }

        void attachButton (juce::AudioProcessorValueTreeState& apvts,
                           const juce::String& parameterId,
                           juce::Button& button)
        {
            if (! validateParameterId (apvts, parameterId))
                return;

            add (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (apvts, parameterId, button));
        }

        void attachComboBox (juce::AudioProcessorValueTreeState& apvts,
                             const juce::String& parameterId,
                             juce::ComboBox& comboBox)
        {
            if (! validateParameterId (apvts, parameterId))
                return;

            add (std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (apvts, parameterId, comboBox));
        }

    private:
        struct AttachmentBase
        {
            virtual ~AttachmentBase() = default;
        };

        template <typename T>
        struct AttachmentHolder final : AttachmentBase
        {
            explicit AttachmentHolder (T attachmentIn) : attachment (std::move (attachmentIn)) {}
            T attachment;
        };

        template <typename T>
        void add (T attachment)
        {
            attachments.push_back (std::make_unique<AttachmentHolder<T>> (std::move (attachment)));
        }

        std::vector<std::unique_ptr<AttachmentBase>> attachments;
    };

}
