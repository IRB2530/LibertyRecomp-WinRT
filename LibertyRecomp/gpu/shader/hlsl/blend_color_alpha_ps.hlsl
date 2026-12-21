Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

cbuffer PixelShaderConstants : register(b1)
{
    float4 g_Padding[150];
    float4 g_SrcAlpha_DestAlpha;
};

float4 shaderMain(in float4 iPos : SV_Position, in float4 iTexCoord0 : TEXCOORD0) : SV_Target0
{
    float4 color = g_Texture.Sample(g_Sampler, iTexCoord0.xy);
    color.rgb *= color.a * g_SrcAlpha_DestAlpha.x;
    color.a = g_SrcAlpha_DestAlpha.y + (1.0 - color.a) * g_SrcAlpha_DestAlpha.x;
    return color;
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
