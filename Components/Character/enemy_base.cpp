#include "pch.h"
#include "enemy_base.h"

#include "../enemy_manager.h"

CEREAL_REGISTER_TYPE(spring_bloom::EnemyBase)

spring_bloom::EnemyBase::EnemyBase()
{
    SetTag(kCharacterTag::kEnemy);
}
void spring_bloom::EnemyBase::OnConstructed()
{
    EnemyManager::Instance()->RegisterEnemy(shared_from_base<EnemyBase>());
}

void spring_bloom::EnemyBase::OnDestroy()
{
    EnemyManager::Instance()->UnRegisterEnemy(shared_from_base<EnemyBase>());
} 