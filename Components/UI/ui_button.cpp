#include "pch.h"
#include "ui_button.h"

#include "application.h"
#include "engine_time.h"
#include "gui.h"
#include "input.h"
#include "../../Settings/game_settings.h"
#include "Components/rect_transform.h"

namespace spring_bloom
{

void UIButton::OnAwake()
{
    m_button_state_ = kButtonState::kNormal;
    if (auto image = m_image_.CastedLock())
        image->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("Albedo", m_normal_texture_);
}

void UIButton::OnInspectorGui()
{
    engine::Gui::PropertyField("Image", m_image_);
    engine::Gui::PropertyField("Normal", m_normal_texture_);
    engine::Gui::PropertyField("Select", m_selected_texture_);
    engine::Gui::PropertyField("Pressed", m_pressed_texture_);
}

void UIButton::OnUpdate()
{
    if (m_image_.Lock() == nullptr || m_normal_texture_.Lock() == nullptr || m_selected_texture_.Lock() == nullptr || m_pressed_texture_.Lock() == nullptr)
        return;

    UpdateMousePosition(engine::Input::MousePosition());

    m_rect_ = m_image_.CastedLock()->GameObject()->GetComponent<engine::RectTransform>()->CalculateScreenRect();
    m_rect_.pos.y = -m_rect_.pos.y;
    m_rect_.pos += Vector2(static_cast<float>(engine::Application::WindowWidth()), static_cast<float>(engine::Application::WindowHeight())) * 0.5f;
}

void UIButton::UpdateMousePosition(const Vector2 pos)
{
    const bool is_contains = m_rect_.Contains(pos);
    
    if (is_contains && !m_is_hovering_)
    {
        m_prev_update_frame_ = engine::Time::Get()->Frames() + 1;
        m_is_hovering_ = true;
    }
    
    if (!is_contains && m_is_hovering_)
    {
        m_prev_update_frame_ = engine::Time::Get()->Frames() + 1;
        m_is_hovering_ = false;
    }
}

bool UIButton::IsHovering() const
{
    return m_is_hovering_;
}

bool UIButton::IsHoveringStartedThisFrame() const
{
    return m_prev_update_frame_ == engine::Time::Get()->Frames() - 1 && m_is_hovering_;
}

bool UIButton::IsHoveringEndedThisFrame() const
{
    return m_prev_update_frame_ == engine::Time::Get()->Frames() - 1 && !m_is_hovering_;
}

engine::Rect UIButton::GetRect() const
{
    return m_rect_;
}

void UIButton::SetIsSelected(const bool selected)
{
    if (selected && m_button_state_ == kButtonState::kNormal)
    {
        m_button_state_ = kButtonState::kSelect;
        m_image_.CastedLock()->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("Albedo", m_selected_texture_);
    }
    else if (!selected && m_button_state_ == kButtonState::kSelect)
    {
        m_button_state_ = kButtonState::kNormal;
        m_image_.CastedLock()->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("Albedo", m_normal_texture_);
    }
    else if (!selected && m_button_state_ == kButtonState::kPress)
    {
        m_button_state_ = kButtonState::kNormal;
        m_image_.CastedLock()->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("Albedo", m_normal_texture_);
    }
}

void UIButton::SetPressed(const bool pressed)
{
    if (pressed && m_button_state_ == kButtonState::kSelect)
    {
        m_button_state_ = kButtonState::kPress;
        m_image_.CastedLock()->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("Albedo", m_pressed_texture_);
    }
    else if (!pressed && m_button_state_ == kButtonState::kPress)
    {
        m_button_state_ = kButtonState::kSelect;
        m_image_.CastedLock()->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("Albedo", m_selected_texture_);
        events.Invoke();
    }
}

bool UIButton::IsSelected() const
{
    return m_button_state_ == kButtonState::kSelect;
}

bool UIButton::IsPressed() const
{
    return m_button_state_ == kButtonState::kPress;
}
}

CEREAL_REGISTER_TYPE(spring_bloom::UIButton)