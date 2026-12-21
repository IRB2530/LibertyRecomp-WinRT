cbuffer VertexShaderConstants : register(b0)
{
    float4 g_Padding0[180];
    float4 g_ViewportSize;
    float4 g_Padding1[65];
    float4 g_Z;
};

void shaderMain(
    in float4 iPosition0 : POSITION0,
    in float4 iColor0 : COLOR0,
    in float4 iTexCoord0 : TEXCOORD0,
    out float4 oPos : SV_Position,
    out float4 oTexCoord0 : TEXCOORD0,
    out float4 oTexCoord1 : TEXCOORD1)
{
    oPos.xy = iPosition0.xy * g_ViewportSize.zw * float2(2.0, -2.0) + float2(-1.0, 1.0);
    oPos.z = g_Z.x;
    oPos.w = 1.0;
    oTexCoord0 = iColor0.wxyz;
    oTexCoord1 = float4(iTexCoord0.xy, 0.0, 0.0);
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
