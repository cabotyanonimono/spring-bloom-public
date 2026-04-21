#pragma once
#include "Components/component.h"

namespace spring_bloom
{
class MainCameraSetter : public engine::Component
{
public:

    void OnAwake() override;
    
    template <class Archive>
void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this)
        );
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::MainCameraSetter, 1)