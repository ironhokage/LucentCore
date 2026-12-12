cbuffer Constants
{
    float4x4 g_ViewProj;
    float4x4 g_Rotation;
};

struct VSInput
{
    // Vertex attributes
    float3 Pos    : ATTRIB0;
    float2 UV     : ATTRIB1;
    float3 Normal : ATTRIB2; 

    // Instance attributes
    float4 MtrxRow0 : ATTRIB3;
    float4 MtrxRow1 : ATTRIB4;
    float4 MtrxRow2 : ATTRIB5;
    float4 MtrxRow3 : ATTRIB6;
    float  TexArrIndex : ATTRIB7;
};

struct PSInput 
{ 
    float4 Pos    : SV_POSITION;
    float2 UV     : ATTRIB1;
    float3 Normal : ATTRIB2;
    float  TexIndex : TEXCOORD0;
};

// Note that if separate shader objects are not supported (this is only the case for old GLES3.0 devices), vertex
// shader output variable name must match exactly the name of the pixel shader input variable.
// If the variable has structure type (like in this example), the structure declarations must also be identical.
void main(in  VSInput VSIn,
          out PSInput PSIn) 
{
    // HLSL matrices are row-major while GLSL matrices are column-major. We will
    // use convenience function MatrixFromRows() appropriately defined by the engine
    float4x4 InstanceMatr = MatrixFromRows(VSIn.MtrxRow0, VSIn.MtrxRow1, VSIn.MtrxRow2, VSIn.MtrxRow3);
    // Apply rotation
    float4 TransformedPos = mul(float4(VSIn.Pos,1.0), g_Rotation);
    // Apply instance-specific transformation
    TransformedPos = mul(TransformedPos, InstanceMatr);
    // Apply view-projection matrix
    PSIn.Pos = mul(TransformedPos, g_ViewProj);
    PSIn.UV  = VSIn.UV;
    PSIn.Normal = normalize(
    mul(
        mul(float4(VSIn.Normal, 0.0), g_Rotation),
        InstanceMatr
    ).xyz);
    // Pass texture array index to pixel shader
    PSIn.TexIndex = VSIn.TexArrIndex;
}