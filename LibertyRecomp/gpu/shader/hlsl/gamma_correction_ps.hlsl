Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

cbuffer SharedConstants : register(b2)
{
    float g_Gamma;
    float3 g_Pad;
};

float4 shaderMain(in float4 position : SV_Position, in float2 texCoord : TEXCOORD0) : SV_Target
{
    float4 color = g_Texture.Sample(g_Sampler, texCoord);
    color.rgb = pow(max(color.rgb, 0.0001), g_Gamma);
    return color;
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
