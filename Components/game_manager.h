#pragma once
#include <Coroutine/coroutine_manager.h>

#include "Asset/asset_ptr.h"
#include "Character/character_base.h"
#include "Components/component.h"

namespace spring_bloom
{
enum GameState : uint32_t
{
    kPlay,
    kLose,
    kWin
};

class GameManager : public engine::Component
{
    GameState m_game_state_ = kPlay;
    engine::AssetPtr<CharacterBase> m_kill_target_;
    
public:
    inline static engine::CoroutineManager coroutine;

    GameState GameState() const;
    [[nodiscard]] bool IsGameOver() const;
    
    void OnAwake() override;
    void OnInspectorGui() override;
    void OnUpdate() override;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(cereal::base_class<Component>(this));

        if (version >= 3)
        {
            ar(CEREAL_NVP(m_kill_target_));
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::GameManager, 3)