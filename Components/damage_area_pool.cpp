#include "pch.h"
#include "damage_area_pool.h"

#include "gui.h"
#include "Physics/capsule_collider.h"

namespace spring_bloom
{
DamageAreaPool *DamageAreaPool::Instance()
{
    static DamageAreaPool *instance = new DamageAreaPool;
    return instance;
}

void DamageAreaPool::OnAwake()
{
    for (auto damage_area : m_damage_areas_)
    {
        auto casted_damage_area = damage_area.CastedLock();
        if (casted_damage_area == nullptr)
            continue;

        m_free_damage_area_index_.emplace(casted_damage_area->m_damage_area_index_);
    }
}

void DamageAreaPool::OnInspectorGui()
{
    for (int i = 0; i < kNumDamageAreas; ++i)
    {
        ImGui::PushID(i);
        if (engine::Gui::PropertyField("DamageArea" + i, m_damage_areas_[i]))
        {
            if (auto damage_area = m_damage_areas_[i].CastedLock())
                damage_area->m_damage_area_index_ = i;
        }
        ImGui::PopID();
    }
}

std::shared_ptr<DamageArea> DamageAreaPool::CreateDamageArea(AttackInstance *attack_instance)
{
    auto instance = Instance();
    if (instance->m_free_damage_area_index_.empty())
        return nullptr;

    auto handle_it = instance->m_free_damage_area_index_.begin();
    auto handle = *handle_it;
    instance->m_free_damage_area_index_.erase(handle);

    const auto damage_area = instance->m_damage_areas_[handle].CastedLock();

    const auto damage_area_go = damage_area->GameObject();
    damage_area_go->SetActive(true);

    damage_area->SetAttackInstance(attack_instance);

    return damage_area;
}

void DamageAreaPool::ReleaseDamageArea(const std::shared_ptr<DamageArea> &damage_area)
{
    Instance()->m_free_damage_area_index_.emplace(damage_area->m_damage_area_index_);

    damage_area->ReleaseAttackInstance();

    const auto go = damage_area->GameObject();
    go->SetActive(false);
}
}

CEREAL_REGISTER_TYPE(spring_bloom::DamageAreaPool);