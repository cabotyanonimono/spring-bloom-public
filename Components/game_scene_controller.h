#pragma once
#include "game_manager.h"
#include "result_screen.h"
#include "scene_transition_controller.h"
#include "Asset/asset_ptr.h"
#include "Components/component.h"

namespace spring_bloom
{
class GameSceneController : public engine::Component
{
    constexpr static float kDeadDelayTime = 3.0f;
    engine::AssetPtr<Fade> m_fade_;
    engine::AssetPtr<GameManager> m_game_manager_;
    engine::AssetPtr<ResultScreen> m_result_screen_;
    engine::AssetPtr<SceneTransitionController> m_scene_transition_controller_;
    CooldownManager<int> m_cooldown_manager_;

public:
    
    void OnInspectorGui() override;
    void OnAwake() override;
    void OnUpdate() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this),
            CEREAL_NVP(m_game_manager_),
            CEREAL_NVP(m_scene_transition_controller_)
        );

        if (version >= 2)
        {
            ar(CEREAL_NVP(m_result_screen_));
        }

        if (version >= 3)
        {
            ar(CEREAL_NVP(m_fade_));
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::GameSceneController, 3)