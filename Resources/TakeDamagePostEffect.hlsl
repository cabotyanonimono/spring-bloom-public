Texture2D<float4> tex : register(t4);
SamplerState smp : register(s0);

cbuffer Time : register(b5)
{
    float time;
}

cbuffer Intensity : register(b6)
{
    float intensity;
}

struct VSOutput
{
    float4 svpos : SV_POSITION;
    float2 uv : TEXCOORD;
};

struct VSInput
{
    float3 pos : POSITION; // 頂点座標
    float4 color : COLOR; // 頂点色
    float3 normal : NORMAL; // 法線
    float4 tangent : TANGENT; // 接空間
    float2 uv1 : TEXCOORD; // UV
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

float Random(float2 st)
{
    return frac(sin(dot(st.xy, float2(12.9898, 78.233))) * 43758.5453123);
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
    float2 flipped_uv = float2(input.uv.x, 1.0 - input.uv.y);
    float2 dir = flipped_uv - 0.5f;
    float dist = length(dir);

    float wave = sin(dist * 15.0 - time * 20.0) * 0.01 * intensity;
    float2 distorted_uv = flipped_uv + normalize(dir) * wave;

    float3 color = 0;
    float spread = 0.02 * intensity * dist;

    for (int i = 0; i < 8; ++i)
    {
        float t = (float)i / 7.0;
        float2 sample_uv = distorted_uv + dir * (spread * t);

        color.r += tex.Sample(smp, sample_uv * (1.0 + 0.01 * intensity)).r;
        color.g += tex.Sample(smp, sample_uv).g;
        color.b += tex.Sample(smp, sample_uv * (1.0 - 0.01 * intensity)).b;
    }
    color /= 8.0;

    float vignette = smoothstep(1.5, 0.4, dist * (1.0 + intensity));
    float3 blood_color = float3(1.0, 0.05, 0.05);

    float grain = Random(flipped_uv + time) * 0.08 * intensity;

    float3 final_color = lerp(color * blood_color, color, vignette);
    final_color += grain;

    return float4(final_color, 1.0);
}