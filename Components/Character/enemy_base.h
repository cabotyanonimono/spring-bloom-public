#pragma once
#include "character_base.h"

namespace spring_bloom
{
class EnemyBase : public CharacterBase
{
    friend class EnemyManager;
public:
    
    EnemyBase();

    void OnConstructed() override;
    void OnDestroy() override;
};
}