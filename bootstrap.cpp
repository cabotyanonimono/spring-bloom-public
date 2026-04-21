#include "pch.h"
#include "Engine/engine.h"
#include "application.h"
#include "component_registry.h"
#include "default_scene_generator.h"
#include "spring_bloom_default_scene_generator.h"
#include "Editor/editor.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    spring_bloom::ComponentRegistry::RegisterComponents();

    engine::Engine::on_init.AddListener([] {
        editor::Editor::Instance()->Attach();
    });
    engine::Engine::on_default_scene_creation.AddListener([] {
        SpringBloomDefaultSceneGenerator::CreateDefaultScene();
    });
    engine::Application::Instance()->Run();

    return 0;
}