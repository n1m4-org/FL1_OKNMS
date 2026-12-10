// 地面の霧：XZ の 1×1 の板の頂点を、霧の厚みの分だけ持ち上げる。Actor の Scale が窓の大きさ、位置が窓の中心（回転は掛けない）
#include "GroundFog.hlsli"

struct TransformationMatrix
{
    float4x4 World;
    float4x4 WorldIT;
};

ConstantBuffer<TransformationMatrix> gTransformationMatrix : register(b0);

struct VertexShaderInput
{
    float4 pos : POSITION;
    float2 texcoord : TEXCOORD0;
    float3 normal : NORMAL0;
};

static const float kSlopeStep = 0.3; // 面の傾きを取る幅（m）

FogVertex main(VertexShaderInput input)
{
    float2 fieldUv = input.pos.xz + 0.5;
    float4 worldPos = mul(float4(input.pos.x, 0.0, input.pos.z, 1.0), gTransformationMatrix.World);
    float windowSize = length(gTransformationMatrix.World[0].xyz);
    float uvStep = kSlopeStep / windowSize;

    float thickness = FogThickness(fieldUv, worldPos.xz);
    float slopeX = FogThickness(fieldUv + float2(uvStep, 0.0), worldPos.xz + float2(kSlopeStep, 0.0))
                 - FogThickness(fieldUv - float2(uvStep, 0.0), worldPos.xz - float2(kSlopeStep, 0.0));
    float slopeZ = FogThickness(fieldUv + float2(0.0, uvStep), worldPos.xz + float2(0.0, kSlopeStep))
                 - FogThickness(fieldUv - float2(0.0, uvStep), worldPos.xz - float2(0.0, kSlopeStep));

    FogVertex output;
    output.worldPos = worldPos.xyz + float3(0.0, thickness, 0.0);
    output.pos = mul(float4(output.worldPos, 1.0), gView.viewProj);
    output.normal = normalize(float3(-slopeX, 2.0 * kSlopeStep, -slopeZ));
    output.fieldUv = fieldUv;
    output.thickness = thickness;
    output.viewDepth = output.pos.w;
    output.windowSize = windowSize;
    return output;
}
