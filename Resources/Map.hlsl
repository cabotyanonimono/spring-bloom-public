#include "Light.hlsli"

cbuffer Transform : register (b0)
{
    float4x4 World;
}
cbuffer Transforms : register (b1)
{
    float4x4 View;
    float4x4 Proj;
}

StructuredBuffer<float4x4> BoneMatrices : register (t0);

struct VSInput
{
    float3 pos : POSITION;
    float4 color : COLOR;
    float3 normal : NORMAL;
    float4 tangent : TANGENT;
    float2 uv : TEXCOORD0;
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

struct VSOutput
{
    float4 svpos : SV_POSITION;
    float3 normal : NORMAL;
    float4 color : COLOR;
    float2 uv : TEXCOORD0;
	float3 world_pos : WORLDPOS;
};

float3x3 ExtractRotation(float4x4 m)
{
    return float3x3(
        m[0].xyz,
        m[1].xyz,
        m[2].xyz
    );
}

static const float4x4 identityMatrix = {
    1, 0, 0, 0,
    0, 1, 0, 0,
    0, 0, 1, 0,
    0, 0, 0, 1
};

cbuffer GoblinPos : register(b5)
{
    float3 goblin_pos;
}

cbuffer TimeRatio : register(b6)
{
    float time_ratio;
}

cbuffer TimeRatio : register(b7)
{
    float hip_drop_distance_;
}

VSOutput vrt(VSInput input)
{
    VSOutput output = (VSOutput)0;

    float4 localPos = float4(input.pos, 1.0f);
    float3 localNormal = input.normal;

    float4 skinnedPos = 0;
    float3 skinnedNormal = 0;

    [unroll]
    for (int i = 0; i < 4; ++i)
    {
        float w = input.bone_weight[i];
        if (w > 0)
        {
            float4x4 boneMatrix = BoneMatrices[input.bone_id[i]];
            skinnedPos += mul(boneMatrix, localPos) * w;
            skinnedNormal += mul((float3x3)boneMatrix, localNormal) * w;
        }
    }

    if (input.bones_per_vertex != 0)
    {
        localPos = skinnedPos;
        localNormal = skinnedNormal;
    }

    float4 worldPos = mul(World, localPos);
    float4 projPos = mul(Proj, mul(View, worldPos));

    float3 worldNormal = mul((float3x3)World, localNormal);

    output.svpos = projPos;
    output.normal = normalize(worldNormal);
    output.color = input.color;
    output.uv = input.uv;
    output.world_pos = worldPos.xyz;
    return output;
}

float4 pix(VSOutput input) : SV_TARGET
{
    float distance = length(goblin_pos - input.world_pos);
    float current_warning_area = hip_drop_distance_ * time_ratio;
    float4 warning_color = float4(0,0,0,0);

    if (distance <= current_warning_area)
        warning_color = float4(1, 0, 0, 0.8);
    else if(distance <= hip_drop_distance_)
        warning_color = float4(1, 0.5, 0, 0.5);

    float2 flipped_uv = float2(input.uv.x, 1.0 - input.uv.y);
    float4 main_color = _MainTex.Sample(smp, flipped_uv);

    main_color.rgb = lerp(main_color.rgb, warning_color.rgb, warning_color.a);
	main_color.a = 1.0f;

    return float4(main_color);
}