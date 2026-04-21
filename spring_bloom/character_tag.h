#pragma once

enum class kCharacterTag : uint32_t
{
    kNone = 0,
    kPlayer = 1 << 0,
    kEnemy = 1 << 1,
    kBoss = 1 << 2,
};

inline kCharacterTag operator|(kCharacterTag lhs, kCharacterTag rhs)
{
    using U = std::underlying_type_t<kCharacterTag>;
    return static_cast<kCharacterTag>(static_cast<U>(lhs) | static_cast<U>(rhs));
}

inline kCharacterTag operator&(kCharacterTag lhs, kCharacterTag rhs)
{
    using U = std::underlying_type_t<kCharacterTag>;
    return static_cast<kCharacterTag>(static_cast<U>(lhs) & static_cast<U>(rhs));
}

inline kCharacterTag operator|=(kCharacterTag& lhs, const kCharacterTag rhs)
{
    lhs = lhs | rhs;
    return lhs;
}

inline kCharacterTag operator&=(kCharacterTag& lhs, const kCharacterTag rhs)
{
    lhs = lhs & rhs;
    return lhs;
}