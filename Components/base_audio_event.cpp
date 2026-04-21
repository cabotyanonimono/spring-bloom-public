#include "pch.h"
#include "base_audio_event.h"
#include "Audio/audio.h"
#include "gui.h"

namespace spring_bloom
{
void BaseAudioEvent::OnInspectorGui()
{
    engine::Gui::PropertyField("Audio Asset", m_audio_asset_);
}

void BaseAudioEvent::Play()
{
    engine::Audio::Instance()->Play(m_audio_asset_.CastedLock());
}
void BaseAudioEvent::Stop()
{
    m_audio_asset_.CastedLock()->Stop();
}

bool BaseAudioEvent::Playing()
{
    return m_audio_asset_.CastedLock()->IsPlaying();
}
}

CEREAL_REGISTER_TYPE(spring_bloom::BaseAudioEvent)