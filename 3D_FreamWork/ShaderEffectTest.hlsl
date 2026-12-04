
#include "Shader3DCommon.hlsli"

cbuffer EffectBuffer : register(b6)
{
    float4 effectParams; // x=点滅の速さ
    float4 effectTime; // x=時間(秒)
};

float4 PS(PSInput input) : SV_TARGET
{
    float4 c = ShadePixel(input);
    c.rgb *= 0.5f + 0.5f * sin(effectTime.x * effectParams.x);
    return c;
}