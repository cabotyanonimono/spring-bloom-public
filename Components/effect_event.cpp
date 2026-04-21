#include "pch.h"
#include "effect_event.h"

void spring_bloom::EffectEvent::OnInspectorGui()
{
    if (ImGui::Button("Play"))
    {
        Play();
    }
}