#pragma once
#include "../spring_bloom/cooldown_manager.h"
#include "Asset/asset_ptr.h"
#include "Components/component.h"
#include "Components/image.h"
#include "scene.h"
#include "UI/fade.h"

namespace spring_bloom
{
class SceneTransitionController : public engine::Component
{
    engine::AssetPtr<Fade> m_fade_;
    std::string m_scene_path_;
    
    void ChangeScene() const;

public:

    void SetScenePath(const std::string &scene_path);
    void Execute();
    void OnInspectorGui() override;
    void OnUpdate() override;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this)
        );

        if (version >= 2)
        {
            ar(
                CEREAL_NVP(m_scene_path_)
            );
        }

        if (version >= 3)
        {
            ar(
                CEREAL_NVP(m_fade_)
            );
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::SceneTransitionController, 3)