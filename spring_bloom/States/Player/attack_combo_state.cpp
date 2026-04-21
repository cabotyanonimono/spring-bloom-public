#include "pch.h"
#include "attack_combo_state.h"

#include "engine_time.h"
#include "input.h"
#include "../../../math_utils.h"
#include "../../../Components/audio_manager.h"
#include "../../StateMachine/state_machine.h"

namespace spring_bloom::player
{
class UltimateBase;
}

namespace spring_bloom::player::state
{
void AttackCombo::OnEnter()
{
    m_attack_->GameObject()->SetActive(true);
    m_timer_ = 0.0f;

    m_state_machine_.lock()->SetParameter("attack_exit", false);

    if (!m_next_combo_enter_key_ward_.empty())
        m_state_machine_.lock()->SetParameter(m_next_combo_enter_key_ward_, false);

    const auto current_anim_name = m_animator_->GetCurrentAnimName();
    m_animator_->BlendAnim(current_anim_name, m_attack_->GetAnimName(), kAnimBlendSpeed);
}

void AttackCombo::Update()
{
    if (m_target_enemy_ != nullptr)
    {
        const auto enemy_transform = m_target_enemy_->GameObject()->Transform();
        auto forward = enemy_transform->Position() - m_transform_->Position();
        forward.y = 0;
        m_transform_->SetRotation(MathUtils::LookRotationSmooth(forward, Vector3::Up, m_transform_->Rotation(), 15.0f, engine::Time::GetDeltaTime()));
    }
    
    if (const auto state = m_animator_->GetState(m_attack_->GetAnimName());
        state->HasEnded() || state->enabled == false)
    {
        m_state_machine_.lock()->SetParameter("attack_exit", true);
    }
    if (!m_next_combo_enter_key_ward_.empty())
    {
        m_timer_ += engine::Time::GetDeltaTime();
        if (engine::Input::GetMouseLeftDown() && m_timer_ >= m_attack_->GetComboInputStartTime())
        {
            m_combo_enter_ = true;
        }

        if (m_combo_enter_ && m_timer_ >= m_attack_->GetComboStartTime())
        {
            m_state_machine_.lock()->SetParameter(m_next_combo_enter_key_ward_, true);
        }
    }
}

void AttackCombo::OnExit()
{
    m_combo_enter_ = false;
    m_attack_->GameObject()->SetActive(false);
}
AttackCombo::AttackCombo(const std::shared_ptr<AttackComboBase> &attack, const std::shared_ptr<Animator> &animator, std::shared_ptr<EnemyBase> &target_enemy, std::shared_ptr<engine::Transform> transform, std::string next_combo_enter_key_ward): m_transform_(transform),
    m_target_enemy_(target_enemy),
    m_attack_(attack),
    m_animator_(animator),
    m_next_combo_enter_key_ward_(std::move(next_combo_enter_key_ward))
{}
}