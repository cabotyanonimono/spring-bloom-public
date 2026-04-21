#pragma once

namespace spring_bloom
{
class CharacterBase;
}

struct DamageInfo
{
    float damage;
    std::shared_ptr<spring_bloom::CharacterBase> attacker;

    template <class Archive>
    void serialize(Archive &ar)
    {
        ar(damage);
    }
};
