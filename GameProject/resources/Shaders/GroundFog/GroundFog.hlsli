#ifndef GROUND_FOG_HLSLI
#define GROUND_FOG_HLSLI

#include "View.hlsli"
#include "Common.hlsli"
#include "FogNoise.hlsli"

struct FogMaterial
{
    float4 color;      // 霧の色。a は全体の濃さに掛ける
    float density;     // 厚み 1 m あたりの濃さ
    float height;      // 静止のときの厚み（m）
    float liftHeight;  // 持ち上げが最大のときに足す厚み（m）
    float softDepth;   // 奥の物までがこの距離（m）より近い所を薄くする
    float detail;      // 模様の強さ（0 で一様）
    float detailScale; // 模様の細かさ（1 / m）
    float hillScale;   // 厚みのうねりの細かさ（1 / m）
    float hillAmount;  // 厚みのうねりの強さ（0 で平ら）
    float lit;         // 面の向きで明るさを変える割合（0 で一定）
    float ambient;     // ライトに依らない明るさ
    float edgeFade;    // 窓の縁から、半径に対するこの割合の幅で消す
};

// VS と PS が同じ名前・同じレジスタで読む
ConstantBuffer<FogMaterial> gMaterial : register(b5);
ConstantBuffer<View> gView : register(b2);
// GroundFog（スクリプト）が Play 中に毎フレーム渡す。r: 霧の量、g: 1 − 持ち上げ、ba: 模様のずれ（m）。渡されるまでは白 = 静止の霧
Texture2D<float4> gFogField : register(t8);

struct FogVertex
{
    float4 pos : SV_POSITION;
    float3 worldPos : POSITION0;
    float3 normal : NORMAL0;
    float2 fieldUv : TEXCOORD0; // 窓の中の位置（0〜1）
    float thickness : TEXCOORD1;
    float viewDepth : TEXCOORD2;
    nointerpolation float windowSize : TEXCOORD3; // 窓の一辺（m）
};

// その場所の霧の厚み（m）
float FogThickness(float2 fieldUv, float2 positionXZ)
{
    float4 field = gFogField.SampleLevel(gLinearClamp, fieldUv, 0);
    float hills = lerp(1.0, FogNoise(float3(positionXZ * gMaterial.hillScale, gView.time * 0.1)) * 2.0, gMaterial.hillAmount);
    float edge = saturate((1.0 - length(fieldUv * 2.0 - 1.0)) / max(gMaterial.edgeFade, 0.001));
    return (gMaterial.height * field.r * hills + gMaterial.liftHeight * (1.0 - field.g)) * smoothstep(0.0, 1.0, edge);
}

#endif
