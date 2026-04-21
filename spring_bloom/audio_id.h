#pragma once

enum class kAudioId
{
    kPlayerAttackOne,
    kPlayerAttackTwo,
    kPlayerAttackThree,
    kPlayerSkill,
    kPlayerUltimate,
    kPlayerWalk,
    kPlayerHit,

    kGoblinRolling,
    kGoblinHipDrop,
    kGoblinAngry,
    kGoblinAttack,

    kGoblinKingAttack,

    kBattleBgm,
    kWin,
    kLose,

    kCount
};
inline const char *ToString(const kAudioId e)
{
    switch (e)
    {
        case kAudioId::kPlayerAttackOne:
            return "kPlayerAttackOne";
        case kAudioId::kPlayerAttackTwo:
            return "kPlayerAttackTwo";
        case kAudioId::kPlayerAttackThree:
            return "kPlayerAttackThree";
        case kAudioId::kPlayerSkill:
            return "kPlayerSkill";
        case kAudioId::kPlayerUltimate:
            return "kPlayerUltimate";
        case kAudioId::kPlayerWalk:
            return "kPlayerWalk";
        case kAudioId::kPlayerHit:
            return "kPlayerHit";
        case kAudioId::kGoblinRolling:
            return "kGoblinRolling";
        case kAudioId::kGoblinHipDrop:
            return "kGoblinHipDrop";
        case kAudioId::kGoblinAngry:
            return "kGoblinAngry";
        case kAudioId::kGoblinAttack:
            return "kGoblinAttack";
        case kAudioId::kGoblinKingAttack:
            return "kGoblinKingAttack";
        case kAudioId::kBattleBgm:
            return "kBattleBgm";
        case kAudioId::kWin:
            return "kWin";
        case kAudioId::kLose:
            return "kLose";
        case kAudioId::kCount:
            return "kCount";
        default:
            return "unknown";
    }
}