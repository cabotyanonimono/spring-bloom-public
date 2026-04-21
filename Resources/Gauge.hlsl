#include "Utils.hlsli"

struct VSInput
{
    float3 pos : POSITION;
    float2 uv  : TEXCOORD0;
};

struct VSOutput
{
    float4 svpos : SV_POSITION;
    float2 uv    : TEXCOORD0;
};

VSOutput vrt(VSInput input)
{
    VSOutput output;
    output.svpos = float4(input.pos, 1);
    output.uv = input.uv;
    return output;
}

cbuffer Ratio : register(b5)
{
    float ratio;
}

cbuffer Rotation : register(b6)
{
    float rotation;
}

cbuffer Alpha : register(b7)
{
    float alpha;
}

Texture2D tex : register(t4);
SamplerState smp : register(s0);

float4 pix(VSOutput input) : SV_TARGET
{
    float2 flippedUV = float2(input.uv.x, 1.0 - input.uv.y);
    float4 mainColor = tex.Sample(smp, flippedUV);

    float2 p = input.uv - float2(0.5f, 0.5f);

    float2 dir;

    float rad = DegToRad(rotation);

    dir.x = cos(rad);
    dir.y = sin(rad);

    float proj = dot(p, dir);

    float proj01 = proj + 0.5f;

    if(proj01 < ratio)
        return float4(mainColor.rgb, mainColor.a * alpha);

    
    return float4(0,0,0,0);
}