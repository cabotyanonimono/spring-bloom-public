#pragma once
#include "audio_event.h"
#include "Asset/asset_ptr.h"
#include "Audio/audio_source_component.h"
#include "Components/component.h"

namespace spring_bloom
{
class SequencedAudioEvent : public AudioEvent
{

    std::multimap<float, engine::AssetPtr<engine::AudioSourceComponent>> m_audio_keys_;
    float m_timer_ = 0.0f;

public:
    
    void Play() override;
    bool Playing() override;
    
    void OnEnabled() override;
    void OnInspectorGui() override;
    void OnUpdate() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this),
            CEREAL_NVP(m_audio_keys_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::SequencedAudioEvent, 1)