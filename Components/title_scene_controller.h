#pragma once
#include "scene_transition_controller.h"
#include "Audio/audio_source_component.h"
#include "Components/component.h"
#include "UI/ui_button.h"

namespace spring_bloom
{
class TitleSceneController : public engine::Component
{
    engine::AssetPtr<Fade> m_fade_;
    engine::AssetPtr<engine::AudioSourceComponent> m_bgm_;
    engine::AssetPtr<engine::AudioSourceComponent> m_game_start_sound_;
    engine::AssetPtr<SceneTransitionController> m_scene_transition_controller_;

public:

    void OnAwake() override;
    void OnInspectorGui() override;
    void OnUpdate() override;
    
    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this),
            CEREAL_NVP(m_scene_transition_controller_)
        );

        if (version >= 2)
        {
            ar(CEREAL_NVP(m_fade_));
        }
        
        if (version >= 3)
        {
            ar(CEREAL_NVP(m_bgm_));
        }

        if (version >= 4)
        {
            ar(CEREAL_NVP(m_game_start_sound_));
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::TitleSceneController, 4)