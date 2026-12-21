Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

float4 shaderMain(in float4 iPosition : SV_Position, in float4 iTexCoord0 : TEXCOORD0, in float4 iTexCoord1 : TEXCOORD1) : SV_Target
{
    float4 color = g_Texture.Sample(g_Sampler, iTexCoord1.xy) * iTexCoord0;
    clip(color.a - 0.001);
    return color;
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
