#pragma once
#include "Asset/asset_ptr.h"
#include "Components/component.h"
#include "UI/fade.h"
#include "UI/ui_button.h"

enum class kSelectedButton
{
    kNone,
    kTitle,
    kRetry
};

namespace spring_bloom
{
class ResultScreen : public engine::Component
{
    engine::AssetPtr<Fade> m_fade_;
    engine::AssetPtr<UIButton> m_title_button_;
    engine::AssetPtr<UIButton> m_retry_button_;
    kSelectedButton m_selected_button_ = kSelectedButton::kTitle;
    bool m_is_win_ = false;
    
public:
    
    void OnInspectorGui() override;
    void OnEnabled() override;
    
    void SetIsWin(bool is_win);
    void SetOnTitle(const std::function<void()> &callback);
    void SetOnRetry(const std::function<void()> &callback);

    template <class Archive>
    void serialize(Archive &ar, const uint32_t version)
    {
        ar(
            cereal::base_class<Component>(this),
            CEREAL_NVP(m_title_button_),
            CEREAL_NVP(m_retry_button_)
        );
        if (version >= 2)
        {
            ar(CEREAL_NVP(m_fade_));
        }
    }
};
}

CEREAL_CLASS_VERSION(spring_bloom::ResultScreen, 2)
