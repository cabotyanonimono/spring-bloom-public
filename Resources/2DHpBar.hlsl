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

cbuffer HpRatio : register(b5)
{
    float hp_ratio;
}

Texture2D tex : register(t4);
SamplerState smp : register(s0);

float4 pix(VSOutput input) : SV_TARGET
{
    float2 flippedUV = float2(input.uv.x, 1.0 - input.uv.y);
    float4 mainColor = tex.Sample(smp, flippedUV);

    mainColor.r += (1 - input.uv.x) * 0.3f;
    mainColor.g += (1 - input.uv.x) * 0.3f;
    mainColor.b += (1 - input.uv.y) * 0.5f;

    if(input.uv.x < hp_ratio)
        return mainColor;
    
    return float4(0,0,0,0);
}