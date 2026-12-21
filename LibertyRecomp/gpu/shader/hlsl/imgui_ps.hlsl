Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

float4 shaderMain(in float4 position : SV_Position, in float2 uv : TEXCOORD0, in float4 color : COLOR0) : SV_Target
{
    return color * g_Texture.Sample(g_Sampler, uv);
}
