#pragma once
#include "Components/Cinema/cinema_brain_component.h"
#include "Components/Cinema/cinema_camera_component.h"

namespace spring_bloom
{
class CameraDirector : public engine::Component
{
    engine::AssetPtr<engine::CinemaBrainComponent> m_cinema_brain_;
    std::vector<std::pair<float, engine::AssetPtr<engine::CinemaCameraComponent>>> m_cinema_cameras_;

    bool m_executing_ = false;
    size_t m_current_camera_index_ = 0;

public:
    void OnInspectorGui() override;
    void OnUpdate() override;
    
    void Execute();
    void AddTransition(float duration, engine::AssetPtr<engine::CinemaCameraComponent> cinema_camera);

    template <class Archive>
    void serialize(Archive &ar)
    {
        ar(cereal::base_class<Component>(this),CEREAL_NVP(m_cinema_brain_),CEREAL_NVP(m_cinema_cameras_));
    }
};
}