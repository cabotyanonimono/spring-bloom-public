#pragma once

enum class kEffectId
{
    kGoblinHipDrop,
    kGoblinRolling,
    kGoblinAngry,
    kSkill,
    kUltimate,
    kAvoid,

    kCount
};
inline const char *ToString(const kEffectId e)
{
    switch (e)
    {
        case kEffectId::kGoblinHipDrop:
            return "kGoblinHipDrop";
        case kEffectId::kGoblinRolling:
            return "kGoblinRolling";
        case kEffectId::kGoblinAngry:
            return "kGoblinAngry";
        case kEffectId::kSkill:
            return "kSkill";
        case kEffectId::kUltimate:
            return "kUltimate";
        case kEffectId::kAvoid:
            return "kAvoid";
        case kEffectId::kCount:
            return "kCount";
        default:
            return "unknown";
    }
}

