#include "pch.h"
#include "spring_bloom_default_scene_generator.h"

#include "scene_manager.h"
#include "scene.h"
#include "game_object.h"
#include "Audio/audio_listener_component.h"
#include "Components/camera_component.h"
#include "Physics/plane_collider.h"
#include "Rendering/model_importer.h"
#include "Rendering/rendering_settings_component.h"

namespace engine
{
class RenderingSettingsComponent;
class PlaneCollider;
class AudioListenerComponent;
class CameraComponent;
class GameObject;
}

using namespace engine;

void SpringBloomDefaultSceneGenerator::CreateDefaultScene()
{
    std::ifstream ifs("Resources/Scene/Title.scene");
    std::stringstream ss;
    ss << ifs.rdbuf();
    SceneManager::DeserializeScene(ss.str());
    const auto active_scene = SceneManager::GetActiveScene();
    SceneManager::DestroyScene(active_scene->Name());
}

void SpringBloomDefaultSceneGenerator::CreateDefaultCamera()
{
    // Sample scene creation
    const auto camera = Object::Instantiate<GameObject>("Camera");
    camera->AddComponent<CameraComponent>();
    camera->AddComponent<AudioListenerComponent>();

    camera->Transform()->SetLocalPosition({0.0f, 0.85f, 1.5f});
}

void SpringBloomDefaultSceneGenerator::CreateDefaultFloor()
{
    Object::Instantiate<GameObject>("Floor")->AddComponent<PlaneCollider>();
    const auto floor_cube = ModelImporter::LoadModelFromFBX("primitives/Cube.fbx");
    const auto floor_transform = floor_cube->Transform();
    floor_transform->SetLocalPosition({0, 0.0f, 0});
    floor_transform->SetLocalScale({10, 0.001f, 10});
}

void SpringBloomDefaultSceneGenerator::CreatePlayer()
{
    auto go = ModelImporter::LoadModelFromFBX("Enemy/Goblin/GreenGoblin.fbx");
    go->Transform()->SetLocalScale({0.01f, 0.01f, 0.01f});
}

void SpringBloomDefaultSceneGenerator::CreateRenderingSettings()
{
    Object::Instantiate<GameObject>("RenderingSettings")->AddComponent<RenderingSettingsComponent>();
}