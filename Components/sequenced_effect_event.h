#pragma once
#include "effect_event.h"
#include "Components/effekseer_renderer.h"

namespace spring_bloom
{
class SequencedEffectEvent : public EffectEvent
{

    std::multimap<float, engine::AssetPtr<engine::EffekseerRenderer>> m_effect_keys_;
    float m_timer_ = 0.0f;

    engine::AssetPtr<engine::Transform> m_parent_;
    engine::AssetPtr<engine::Transform> m_parent_rotation_;
    bool m_is_follow_ = false;

public:
    
    void Play() override;
    void Stop() override;
    bool Playing() override;
    
    void OnEnabled() override;
    void OnInspectorGui() override;
    void OnUpdate() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this),
            CEREAL_NVP(m_effect_keys_)
        );

        if (version >= 2)
        {
            ar(
                CEREAL_NVP(m_parent_),
                CEREAL_NVP(m_is_follow_)
            );
        }
        
        if (version >= 3)
        {
            ar(
                CEREAL_NVP(m_parent_rotation_)
            );
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::SequencedEffectEvent, 3)