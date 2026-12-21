cbuffer ImGuiConstants : register(b0)
{
    float2 DisplaySize;
    float2 InverseDisplaySize;
    float2 Origin;
    float2 Scale;
};

void shaderMain(in float2 position : POSITION, in float2 uv : TEXCOORD0, in float4 color : COLOR0, out float4 oPos : SV_Position, out float2 oUV : TEXCOORD0, out float4 oColor : COLOR0)
{
    float2 pos = Origin + (position.xy - Origin) * Scale;
    oPos = float4(pos * InverseDisplaySize * float2(2.0, -2.0) + float2(-1.0, 1.0), 0.0, 1.0);
    oUV = uv;
    oColor = color;
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
