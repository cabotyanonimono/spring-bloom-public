#pragma once
#include "Asset/asset_ptr.h"
#include "Audio/audio_source_component.h"
#include "Components/component.h"

namespace spring_bloom
{
class AudioEvent : public engine::Component
{
public:

    void OnInspectorGui() override;
    virtual void Play() = 0;
    virtual void Stop(){}
    virtual bool Playing() = 0;

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::AudioEvent, 1)