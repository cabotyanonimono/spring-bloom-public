#pragma once
#include "cooldown_gauge.h"
#include "../cooldown_ready_pop.h"
#include "../Character/Player/player.h"
#include "Asset/asset_ptr.h"
#include "Components/component.h"

namespace spring_bloom
{
class PlayerUiPresenter : public engine::Component
{
    static constexpr float kCooldownChargingAlpha = 0.5f;
    static constexpr float kCooldownChargedAlpha = 0.8f;
    CooldownManager<int> m_cooldown_manager_;
    std::shared_ptr<Player> m_player_;

    bool m_is_skill_ready_up_ = false;
    engine::AssetPtr<CooldownGauge> m_skill_cooldown_gauge_;
    engine::AssetPtr<CooldownReadyPop> m_skill_cooldown_pop_;

    bool m_is_ultimate_ready_up_ = false;
    engine::AssetPtr<CooldownGauge> m_ultimate_cooldown_gauge_;
    engine::AssetPtr<CooldownReadyPop> m_ultimate_cooldown_pop_;

    void ApplyRatio();
    void OnReadyUpSkill();
    void OnReadyUpUltimate();

public:
    void OnInspectorGui() override;
    void OnAwake() override;
    void OnUpdate() override;


    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this),
           CEREAL_NVP(m_skill_cooldown_gauge_),
           CEREAL_NVP(m_ultimate_cooldown_gauge_)
        );

        if (version >= 2)
        {
            ar(
                CEREAL_NVP(m_skill_cooldown_pop_),
                CEREAL_NVP(m_ultimate_cooldown_pop_)
            );
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::PlayerUiPresenter, 2)