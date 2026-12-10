// 地面の霧の流れを解く（Stable Fluids）。1 フレームに Velocity → Divergence → Pressure を数十回 → Project → Field の順で描く。
// 格子は、追う相手の周りの窓（ワールドの XZ）に張ってある。位置は m、速度は m/s（どちらも x がワールドの X、y がワールドの Z）
#include "FullScreen.hlsli"
#include "Common.hlsli"
#include "FogNoise.hlsli"

// GroundFog.cpp の同じ名前の構造体と一致させること
struct Splat
{
    float4 segment; // xy: 線分の始点、zw: 終点
    float4 shape;   // x: 半径、y: 晴らす強さ、z: 湧き出し、w: 縁を持ち上げる速さ（y〜w は 1 秒あたり）
    float4 motion;  // xy: 引きずる先の速度、z: 引きずる強さ（1 秒あたり）
};

struct SimParams
{
    float4 window;  // xy: 窓の最小の角、z: 窓の一辺、w: 格子の 1 マス（m）
    float4 frame;   // xy: 前のフレームの UV = 今の UV + これ（窓が動いた分）、z: 進める時間（秒）、w: ゲームの時間
    float4 flow;    // x: 風へ戻る速さ、y: 渦を強める強さ、z: 風の速さ、w: 風の模様の細かさ（1 / m）
    float4 field;   // x: 霧が元の量へ戻る速さ、y: 持ち上げが収まる速さ、z: 薄い所へ流れ込む強さ、w: 模様のずれが戻る速さ
    float4 count;   // x: splats の数
    Splat splats[16];
};

ConstantBuffer<SimParams> gSim : register(b0);
Texture2D<float4> gFlow : register(t0);  // rg: 速度、b: 圧力、a: 速度の発散 − 湧き出し
Texture2D<float4> gField : register(t1); // r: 霧の量（静止は 1）、g: 1 − 持ち上げ、ba: 模様のずれ（m）

static const float4 kRestField = float4(1.0, 1.0, 0.0, 0.0);

bool InWindow(float2 uv)
{
    return all(uv == saturate(uv));
}

float2 PositionOf(float2 uv)
{
    return gSim.window.xy + uv * gSim.window.z;
}

float2 CellUv()
{
    float cell = gSim.window.w / gSim.window.z;
    return float2(cell, cell);
}

// 線分からの距離で決まる、乱れの効き（線分の上で 1、半径の reach 倍より外で 0）
float SplatWeight(Splat splat, float2 position, float reach)
{
    float2 along = splat.segment.zw - splat.segment.xy;
    float t = saturate(dot(position - splat.segment.xy, along) / max(dot(along, along), 0.000001));
    float fromSegment = length(position - (splat.segment.xy + along * t));
    return smoothstep(0.0, 1.0, 1.0 - fromSegment / (splat.shape.x * reach));
}

// 乱れの強さに掛ける、場所ごとのむら（平均 1）。押し出しと持ち上げが、きれいな円にならないようにする
float Ragged(float2 position, float frequency)
{
    return 0.4 + 1.2 * FogNoise(float3(position * frequency, gSim.frame.w * 0.5));
}

float Curl(float2 uv, float2 cell)
{
    float left = gFlow.SampleLevel(gPointClamp, uv - float2(cell.x, 0.0), 0).g;
    float right = gFlow.SampleLevel(gPointClamp, uv + float2(cell.x, 0.0), 0).g;
    float down = gFlow.SampleLevel(gPointClamp, uv - float2(0.0, cell.y), 0).r;
    float up = gFlow.SampleLevel(gPointClamp, uv + float2(0.0, cell.y), 0).r;
    return ((right - left) - (up - down)) * 0.5 / gSim.window.w;
}

float VelocityDivergence(float2 uv, float2 cell)
{
    float left = gFlow.SampleLevel(gPointClamp, uv - float2(cell.x, 0.0), 0).r;
    float right = gFlow.SampleLevel(gPointClamp, uv + float2(cell.x, 0.0), 0).r;
    float down = gFlow.SampleLevel(gPointClamp, uv - float2(0.0, cell.y), 0).g;
    float up = gFlow.SampleLevel(gPointClamp, uv + float2(0.0, cell.y), 0).g;
    return ((right - left) + (up - down)) * 0.5 / gSim.window.w;
}

// 窓の外の圧力は 0（霧が窓を自由に出入りする）
float PressureAt(float2 uv)
{
    float pressure = gFlow.SampleLevel(gPointClamp, uv, 0).b;
    return InWindow(uv) ? pressure : 0.0;
}

float PressureAround(float2 uv, float2 cell, out float2 gradient)
{
    float left = PressureAt(uv - float2(cell.x, 0.0));
    float right = PressureAt(uv + float2(cell.x, 0.0));
    float down = PressureAt(uv - float2(0.0, cell.y));
    float up = PressureAt(uv + float2(0.0, cell.y));
    gradient = float2(right - left, up - down) * 0.5 / gSim.window.w;
    return left + right + down + up;
}

// 移流・渦の強調・風・動く物の引きずりで、次の速度を作る。gFlow は前のフレームの結果
float4 Velocity(VertexShaderOutput input) : SV_TARGET
{
    float dt = gSim.frame.z;
    float2 cell = CellUv();
    float2 position = PositionOf(input.texCoord);
    float2 previousUv = input.texCoord + gSim.frame.xy;
    bool hasPrevious = InWindow(previousUv);
    // 窓に新しく入った所には、風だけが吹いている
    float2 wind = FogWind(position, gSim.frame.w, gSim.flow.w) * gSim.flow.z;

    // 移流：ここへ流れ着く霧が、1 フレーム前に居た所の速度を持ってくる
    float4 previous = gFlow.SampleLevel(gPointClamp, previousUv, 0);
    float2 fromUv = previousUv - (hasPrevious ? previous.rg : wind) * dt / gSim.window.z;
    float2 carried = gFlow.SampleLevel(gLinearClamp, fromUv, 0).rg;
    float2 velocity = InWindow(fromUv) ? carried : wind;

    // 渦の強い方へ向かう向きと直交する力を足して、移流でぼやけて消える渦を保つ
    float2 towardVortex = float2(abs(Curl(previousUv + float2(cell.x, 0.0), cell)) - abs(Curl(previousUv - float2(cell.x, 0.0), cell)),
                                 abs(Curl(previousUv + float2(0.0, cell.y), cell)) - abs(Curl(previousUv - float2(0.0, cell.y), cell)));
    towardVortex /= max(length(towardVortex), 0.00001);
    float2 swirl = float2(towardVortex.y, -towardVortex.x) * Curl(previousUv, cell) * gSim.flow.y * gSim.window.w * dt;
    velocity += hasPrevious ? swirl : float2(0.0, 0.0);

    velocity = lerp(velocity, wind, 1.0 - exp(-gSim.flow.x * dt));

    for (int i = 0; i < int(gSim.count.x); i++)
    {
        Splat splat = gSim.splats[i];
        velocity += (splat.motion.xy - velocity) * saturate(SplatWeight(splat, position, 1.0) * splat.motion.z * dt);
    }

    // 圧力は毎フレーム 0 から解く。前の圧力から始めると、押し出しが止んだ後も古い圧力が掛かり続けて、流れが行き過ぎては戻る波になる
    return float4(velocity, 0.0, 0.0);
}

// 圧力で打ち消す量（速度の発散 − 湧き出し）を a に書く。gFlow は Velocity の結果、gField は前のフレームの霧
float4 Divergence(VertexShaderOutput input) : SV_TARGET
{
    float2 position = PositionOf(input.texCoord);
    float2 previousUv = input.texCoord + gSim.frame.xy;
    float amount = gField.SampleLevel(gPointClamp, previousUv, 0).r;
    amount = InWindow(previousUv) ? amount : kRestField.r;

    // 湧き出し（1 秒あたり）：薄くなった所へは、周りから流れ込む
    float inflow = gSim.field.z * (amount - 1.0);
    float source = 0.0;
    for (int i = 0; i < int(gSim.count.x); i++)
    {
        Splat splat = gSim.splats[i];
        float weight = SplatWeight(splat, position, 1.0);
        // 押し出した分は、半径の 2 倍までの輪で吸い込む（押された空気は上へ逃げるので、遠くの霧までは動かさない）。
        // 0.25 は、点の乱れで内側と輪の合計が 0 になる比
        source += (weight - 0.25 * SplatWeight(splat, position, 2.0)) * splat.shape.z * Ragged(position, 0.7);
        // 物が晴らしている所へは流れ込まない（止まっている物へ、周りの霧が吸い込まれ続けない）
        inflow *= weight * splat.shape.y > 0.0 ? 0.0 : 1.0;
    }
    source += inflow;

    float4 flow = gFlow.SampleLevel(gPointClamp, input.texCoord, 0);
    flow.a = VelocityDivergence(input.texCoord, CellUv()) - source;
    return flow;
}

// 圧力のヤコビ反復の 1 回分（∇²p = a を解く）。2 枚の gFlow を交互に書いて繰り返す
float4 Pressure(VertexShaderOutput input) : SV_TARGET
{
    float2 gradient;
    float4 flow = gFlow.SampleLevel(gPointClamp, input.texCoord, 0);
    flow.b = (PressureAround(input.texCoord, CellUv(), gradient) - gSim.window.w * gSim.window.w * flow.a) * 0.25;
    return flow;
}

// 速度から圧力の勾配を引く。残る発散は、湧き出しの分だけになる
float4 Project(VertexShaderOutput input) : SV_TARGET
{
    float2 gradient;
    float4 flow = gFlow.SampleLevel(gPointClamp, input.texCoord, 0);
    PressureAround(input.texCoord, CellUv(), gradient);
    flow.rg -= gradient;
    return flow;
}

// 霧の量・持ち上げ・模様のずれを、流れに乗せて運ぶ。gFlow は Project の結果、gField は前のフレームの霧
float4 Field(VertexShaderOutput input) : SV_TARGET
{
    float dt = gSim.frame.z;
    float2 position = PositionOf(input.texCoord);
    float2 velocity = gFlow.SampleLevel(gPointClamp, input.texCoord, 0).rg;

    // 窓の外から流れて来た霧は、静止の状態
    float2 fromUv = input.texCoord + gSim.frame.xy - velocity * dt / gSim.window.z;
    float4 carried = gField.SampleLevel(gLinearClamp, fromUv, 0);
    carried = InWindow(fromUv) ? carried : kRestField;
    float amount = carried.r;
    float lift = 1.0 - carried.g;

    // 模様は流れた分だけずれて、ゆっくり元の位置へ戻る
    float2 drift = (carried.ba + velocity * dt) * exp(-gSim.field.w * dt);

    // 霧の量は、流れが集まっても濃くしない（濃さを高さにすると、押された霧が波になって見える）
    for (int i = 0; i < int(gSim.count.x); i++)
    {
        Splat splat = gSim.splats[i];
        amount *= 1.0 - saturate(SplatWeight(splat, position, 1.0) * splat.shape.y * dt);
        // 押された霧が集まる輪（半径のあたりが最も高い）を、塊ごとにばらつかせて持ち上げる。
        // むらを細かくすると、急な盛り上がりが視線に対して折り重なり、縁に細い線が出る
        float rim = SplatWeight(splat, position, 2.0);
        lift += 4.0 * rim * (1.0 - rim) * splat.shape.w * dt * Ragged(position, 0.6);
    }

    amount = lerp(amount, 1.0, 1.0 - exp(-gSim.field.x * dt));
    lift *= exp(-gSim.field.y * dt);
    return float4(saturate(amount), 1.0 - saturate(lift), drift);
}
