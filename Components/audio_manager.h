#pragma once
#include "audio_event.h"
#include "../spring_bloom/audio_id.h"
#include "Audio/audio_source_component.h"
#include "Components/component.h"

namespace spring_bloom
{
class AudioManager : public engine::Component
{
    inline static std::unordered_map<kAudioId, engine::AssetPtr<AudioEvent>> m_audios_;

public:
    static AudioManager *Instance();

    void OnEnabled() override;
    void OnInspectorGui() override;

    static bool Playing(kAudioId audio_id);
    static void Play(kAudioId audio_id);
    static void Stop(kAudioId audio_id);

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this),
            CEREAL_NVP(m_audios_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::AudioManager, 1)