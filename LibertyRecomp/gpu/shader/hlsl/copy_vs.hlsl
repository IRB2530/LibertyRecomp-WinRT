void shaderMain(in float4 iPosition : POSITION, in float2 iTexCoord : TEXCOORD0, out float4 position : SV_Position, out float2 texCoord : TEXCOORD0)
{
    position = iPosition;
    texCoord = iTexCoord;
}
