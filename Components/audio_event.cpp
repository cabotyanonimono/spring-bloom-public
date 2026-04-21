#include "pch.h"
#include "audio_event.h"

void spring_bloom::AudioEvent::OnInspectorGui()
{
    if (ImGui::Button("Play"))
    {
        Play();
    }
}

CEREAL_REGISTER_TYPE(spring_bloom::AudioEvent)    