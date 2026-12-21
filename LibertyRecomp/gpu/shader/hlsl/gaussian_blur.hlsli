Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

cbuffer BlurConstants : register(b0)
{
    float4 g_TexelSize;
};

float4 shaderMain(in float4 position : SV_Position, in float2 texCoord : TEXCOORD0) : SV_Target
{
    float4 sum = g_Texture.Sample(g_Sampler, texCoord) * 0.4;
    sum += g_Texture.Sample(g_Sampler, texCoord + float2(g_TexelSize.x, 0.0)) * 0.15;
    sum += g_Texture.Sample(g_Sampler, texCoord - float2(g_TexelSize.x, 0.0)) * 0.15;
    sum += g_Texture.Sample(g_Sampler, texCoord + float2(0.0, g_TexelSize.y)) * 0.15;
    sum += g_Texture.Sample(g_Sampler, texCoord - float2(0.0, g_TexelSize.y)) * 0.15;
    return sum;
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
