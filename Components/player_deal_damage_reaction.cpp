#include "pch.h"
#include "player_deal_damage_reaction.h"

void spring_bloom::player::PlayerDealDamageReaction::PlayDamageEffect(const std::shared_ptr<CharacterBase> &character_base)
{
    std::vector<std::shared_ptr<engine::Transform>> damage_transforms;
    damage_transforms.emplace_back(m_player_left_hand_.CastedLock());
    damage_transforms.emplace_back(m_player_right_hand_.CastedLock());
    auto character_pos = character_base->GameObject()->Transform()->Position();

    auto min_pos = FLT_MAX;
    auto min_index = -1;
    for (auto i = 0; i < damage_transforms.size(); ++i)
    {
        if (auto dist = std::abs((character_pos - damage_transforms[i]->Position()).Length());
            min_pos > dist)
        {
            min_pos = dist;
            min_index = i;
        }
    }

    const auto effekseer_renderer = m_effekseer_renderer_.CastedLock();
    
    effekseer_renderer->GameObject()->Transform()->SetPosition(damage_transforms[min_index]->Position());
    effekseer_renderer->GameObject()->Transform()->SetRotation(damage_transforms[min_index]->Rotation() * Quaternion::CreateFromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), 45.0f));
    effekseer_renderer->Play();
}

void spring_bloom::player::PlayerDealDamageReaction::OnAwake()
{
    if (auto player = m_player_.CastedLock())
    {
        auto render_effect = [this](std::shared_ptr<CharacterBase> enemy, float damage) {
            PlayDamageEffect(enemy);
        };

        m_player_.CastedLock()->on_hit.AddListener(render_effect);
    }
}

void spring_bloom::player::PlayerDealDamageReaction::OnInspectorGui()
{
    engine::Gui::PropertyField("Player", m_player_);
    engine::Gui::PropertyField("Effekseer Renderer", m_effekseer_renderer_);

    engine::Gui::PropertyField("Player Left Hand", m_player_left_hand_);
    engine::Gui::PropertyField("Player Right Hand", m_player_right_hand_);
}

CEREAL_REGISTER_TYPE(spring_bloom::player::PlayerDealDamageReaction)