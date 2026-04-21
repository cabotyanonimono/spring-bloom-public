#pragma once
#include <random>

namespace Utils
{
template <typename T>
float Random(T max)
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<T> dis(0.0f, max);

    return dis(gen);
}

inline bool CheckPercent(const float percent)
{
    return Random(100.0f) < percent;
}
}
