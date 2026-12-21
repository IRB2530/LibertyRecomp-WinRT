void shaderMain(in float4 iPosition : POSITION, in float2 iTexCoord : TEXCOORD0, out float4 position : SV_Position, out float2 texCoord : TEXCOORD0)
{
    position = iPosition;
    texCoord = iTexCoord;
}
// [winrt-arm32] build-ref: IRB2530 | https://github.com/IRB2530 | https://github.com/IRB2530/LibertyRecomp-WinRT
