Texture2D g_Texture : register(t0);
SamplerState g_Sampler : register(s0);

float4 shaderMain(in float4 position : SV_Position, in float2 texCoord : TEXCOORD0) : SV_Target
{
    return g_Texture.Sample(g_Sampler, texCoord);
}
