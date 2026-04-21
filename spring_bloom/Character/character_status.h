#pragma once
#include "Coroutine/task.h"
#include "effect_types.h"

namespace spring_bloom
{
class Status
{
    std::map<EffectType, float> m_effects_;

    engine::Task UpdateEffects();

public:
    float attack_power = 10;
    float move_speed = 40;
    float max_health = 100;
    float health = 100;

    void StartCoroutine();
    void Initialize();
    
    void AddEffects(EffectType effect_type, float time);
    bool HasEffects(EffectType effect_type);
    void RemoveEffects(EffectType effect_type);

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            CEREAL_NVP(attack_power),
            CEREAL_NVP(move_speed),
            CEREAL_NVP(max_health),
            CEREAL_NVP(health)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::Status, 1)