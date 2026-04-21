#include "Light.hlsli"

struct VSOutput
{
    float4 svpos : SV_POSITION;
    float2 uv : TEXCOORD;
};

struct VSInput
{
    float3 pos : POSITION;
    float4 color : COLOR;
    float3 normal : NORMAL;
    float4 tangent : TANGENT;
    float2 uv1 : TEXCOORD;
    float2 uv2 : TEXCOORD1;
    float2 uv3 : TEXCOORD2;
    float2 uv4 : TEXCOORD3;
    float2 uv5 : TEXCOORD4;
    float2 uv6 : TEXCOORD5;
    float2 uv7 : TEXCOORD6;
    float2 uv8 : TEXCOORD7;
    uint bones_per_vertex : BONESPERVERTEX;
    uint4 bone_id : BONEINDEX;
    float4 bone_weight : BONEWEIGHT;
};

cbuffer FadeRadius : register(b5)
{
    float fade_radius;
}

cbuffer UseTexture : register(b6)
{
    int use_texture;
}

VSOutput vrt(VSInput input)
{
    VSOutput output;
    output.svpos = float4(input.pos, 1);
    output.uv = input.uv1;

    return output;
}

float4 pix(VSOutput input) : SV_TARGET
{
    if(fade_radius >= 1.0f)
    {
        return float4(0,0,0,0);
    }
	float2 pos = input.uv - 0.5f;
	float len = length(pos) / 0.70710678f; // 最大を1にする
    
    float fade_len = fade_radius - len;

    float scaled = fade_len * 9.0f;
    float alpha = 1 - lerp(scaled, 1.0f, step(0.1f, fade_len));
    alpha = clamp(alpha, 0.0f, 1.0f);
    if(use_texture == 1)
    {
        float4 main_color = _MainTex.Sample(smp, input.uv);
        return float4(main_color.rgb, main_color.a * alpha);
    }

    return float4(0,0,0,alpha);
}