#pragma once
#include "Components/component.h"

namespace spring_bloom
{
class GameSettings : public engine::Component
{
    inline static bool m_is_mouse_mode_ = true; 
public:
    static bool IsMouseMode();
    
};
}