#ifndef GROUND_FOG_NOISE_HLSLI
#define GROUND_FOG_NOISE_HLSLI

// 整数のビットを混ぜる（lowbias32）
uint FogMix(uint n)
{
    n ^= n >> 16;
    n *= 0x7feb352du;
    n ^= n >> 15;
    n *= 0x846ca68bu;
    n ^= n >> 16;
    return n;
}

// 格子の点ごとの乱数（0〜1）
float FogHash(int3 cell)
{
    uint n = FogMix(uint(cell.x) + FogMix(uint(cell.y) + FogMix(uint(cell.z))));
    return float(n >> 8) * (1.0 / 16777216.0);
}

// 格子の点の乱数を滑らかにつないだ値（0〜1）。p が 1 進むと、模様が 1 つ分変わる
float FogNoise(float3 p)
{
    int3 cell = int3(floor(p));
    float3 t = frac(p);
    t = t * t * (3.0 - 2.0 * t);
    float x00 = lerp(FogHash(cell), FogHash(cell + int3(1, 0, 0)), t.x);
    float x10 = lerp(FogHash(cell + int3(0, 1, 0)), FogHash(cell + int3(1, 1, 0)), t.x);
    float x01 = lerp(FogHash(cell + int3(0, 0, 1)), FogHash(cell + int3(1, 0, 1)), t.x);
    float x11 = lerp(FogHash(cell + int3(0, 1, 1)), FogHash(cell + int3(1, 1, 1)), t.x);
    return lerp(lerp(x00, x10, t.y), lerp(x01, x11, t.y), t.z);
}

// 大きい模様に細かい模様を重ねた値（0〜1）
float FogCloud(float3 p)
{
    return FogNoise(p) * 0.5 + FogNoise(p * 2.07 + 11.3) * 0.3 + FogNoise(p * 4.3 + 5.1) * 0.2;
}

// 発散の無い、ゆっくり変わる風の向き（大きさは 1 前後）。ノイズの勾配を 90 度回して作る
float2 FogWind(float2 positionXZ, float time, float frequency)
{
    const float kStep = 0.25; // 勾配を取る幅（模様 1 つ分に対する割合）
    float3 p = float3(positionXZ * frequency, time * 0.08);
    float dx = FogNoise(p + float3(kStep, 0.0, 0.0)) - FogNoise(p - float3(kStep, 0.0, 0.0));
    float dz = FogNoise(p + float3(0.0, kStep, 0.0)) - FogNoise(p - float3(0.0, kStep, 0.0));
    return float2(dz, -dx) / kStep;
}

#endif
