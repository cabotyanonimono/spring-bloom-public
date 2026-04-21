#include "pch.h"
#include "attack_normal.h"
#include "../Player/player.h"
#include "../../Components/damage_area.h"
#include "gui.h"

namespace spring_bloom
{
std::string AttackNormal::GetAnimName()
{
    return m_anim_name_;
}

void AttackNormal::OnInspectorGui()
{
    char buf[256];
    strncpy_s(buf, sizeof(buf), m_anim_name_.c_str(), _TRUNCATE);
    buf[sizeof(buf) - 1] = '\0';

    if (ImGui::InputText("Anim Name", buf, sizeof(buf), 0))
    {
        // キーが変更された場合
        if (m_anim_name_ != buf)
        {
            m_anim_name_ = std::move(buf);
        }
    }
    AttackBase::OnInspectorGui();
}
}

CEREAL_REGISTER_TYPE(spring_bloom::AttackNormal)