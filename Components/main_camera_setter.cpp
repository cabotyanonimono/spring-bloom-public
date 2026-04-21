#include "pch.h"
#include "main_camera_setter.h"

#include "game_object.h"
#include "Components/camera_component.h"

void spring_bloom::MainCameraSetter::OnAwake()
{
    engine::CameraComponent::SetMainCamera(GameObject()->GetComponent<engine::CameraComponent>());
}

CEREAL_REGISTER_TYPE(spring_bloom::MainCameraSetter)