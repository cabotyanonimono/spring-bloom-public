#ifndef UTILS_HLSLI
#define UTILS_HLSLI

static const float PI = 3.14159265359;

inline float RadToDeg(float rad)
{
    return rad * 180.0 / PI;
}

inline float DegToRad(float deg)
{
    return deg * PI / 180.0;
}

#endif