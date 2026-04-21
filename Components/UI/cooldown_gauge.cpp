#include "pch.h"
#include "cooldown_gauge.h"

#include "Components/rect_transform.h"

namespace spring_bloom
{
void CooldownGauge::SetAlpha(const float alpha)
{
    m_image_.CastedLock()->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("Alpha", alpha);
}

void CooldownGauge::SetRatio(const float ratio)
{
    m_image_.CastedLock()->shared_material.CastedLock()->p_shared_material_block->SetMaterialData("Ratio", ratio);
}

void CooldownGauge::OnInspectorGui()
{
    engine::Gui::PropertyField("Image", m_image_);
}
}

CEREAL_REGISTER_TYPE(spring_bloom::CooldownGauge)