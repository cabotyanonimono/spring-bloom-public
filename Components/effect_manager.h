#pragma once
#include "effect_event.h"
#include "../spring_bloom/effect_id.h"
#include "Asset/asset_ptr.h"
#include "Components/component.h"

namespace spring_bloom
{
class EffectManager : public engine::Component
{
    inline static std::unordered_map<kEffectId, engine::AssetPtr<EffectEvent>> m_effects_;

public:
    static EffectManager *Instance();

    void OnEnabled() override;
    void OnInspectorGui() override;

    static bool Playing(kEffectId effect_id);
    static void Play(kEffectId effect_id);
    static void Stop(kEffectId effect_id);

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this),
            CEREAL_NVP(m_effects_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::EffectManager, 1)