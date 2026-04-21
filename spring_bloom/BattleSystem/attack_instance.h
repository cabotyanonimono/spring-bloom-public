#pragma once
#include "damage_info.h"
#include "event.h"

namespace spring_bloom
{
class AttackInstance : public engine::Inspectable
{
    friend class DamageArea;

    bool m_enabled_ = false;
    DamageInfo m_damage_info_ = {};
    float m_current_hit_timer_ = 0;
    int m_current_hit_index_ = 0;
    std::vector<std::pair<float, float>> m_hits_;
    std::unordered_set<std::shared_ptr<CharacterBase>> m_hit_map_;

    [[nodiscard]] bool CanHit(const std::shared_ptr<CharacterBase> &character) const;
    void OnHit(std::shared_ptr<CharacterBase> character);

public:
    engine::Event<std::shared_ptr<CharacterBase>, float> on_hit;
    
    void OnInspectorGui() override;
    void Update();
    
    void Initialize();

    void SetDamageInfo(const DamageInfo &damage_info);
    
    void Activate();
    [[nodiscard]] bool HasEnded() const;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            CEREAL_NVP(m_hits_)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::AttackInstance, 1)