#pragma once
#include "audio_event.h"

namespace spring_bloom
{
class BaseAudioEvent : public AudioEvent
{
    engine::AssetPtr<engine::AudioSourceComponent> m_audio_asset_;
    
public:

    void OnInspectorGui() override;
    void Play() override;
    void Stop() override;
    bool Playing() override;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this),
            CEREAL_NVP(m_audio_asset_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::BaseAudioEvent, 1)