#pragma once
#include "ActorRef.h"
#include "RenderGraph.h"
#include "Script.h"
#include "Vector2.h"

#include <array>
#include <cstdint>
#include <vector>

namespace Tako {
    class Object3d;
    class Shader;
}

/// <summary>
/// 地面の霧をかき乱す 1 つ分（GroundFog::AddSplat に渡す）。位置と速度はワールドの XZ で、Vector2 の x が X、y が Z
/// </summary>
struct FogSplat {
    Tako::Vector2 from{};             ///< 線分の始点（動く物なら、前のフレームの位置）
    Tako::Vector2 to{};               ///< 線分の終点（今の位置）。from と同じなら点になる
    float         radius     = 1.0f;  ///< 線分から、この距離（m）まで効く
    Tako::Vector2 velocity{};         ///< 霧を引きずる先の速度（m/s）
    float         drag       = 0.0f;  ///< 引きずる強さ（1 秒あたり）
    float         clear      = 0.0f;  ///< 晴らす強さ（1 秒あたり）
    float         source     = 0.0f;  ///< 湧き出し（1 秒あたり）。正なら周りへ押し出し、負なら集める。動くのは、半径の 2 倍までの霧
    float         lift       = 0.0f;  ///< 半径のあたりの霧を持ち上げる速さ（1 秒あたり）
};

/// <summary>
/// 地面に立ち込める霧。Target の周り（空なら、この Actor の位置）の窓の中で、霧の流れ（Stable Fluids）をピクセルシェーダーで解き、結果を同じ Actor の Mesh（マテリアルは GroundFog）へ渡す。
/// Mesh のモデルは XZ の 1×1 の板（fog_grid.obj）で、この Actor の位置と Scale を窓に合わせて毎フレーム書き換える
/// </summary>
TCLASS(Requires = "MeshComponent")
class GroundFog : public Tako::Script {
    GENERATED_BODY()

public: //メンバー関数
    void BeginPlay() override;

    void LateTick(float deltaTime) override;

    void Draw() override;

    void EndPlay() override;

    /// <summary>
    /// 次に流れを進めるときにだけ効く乱れを足す。1 回に 16 個までで、あふれた分は捨てる
    /// </summary>
    void AddSplat(const FogSplat& splat);

    /// <summary>
    /// seconds 秒かけて弱まる乱れを掛ける（爆発・着地のように、短い間だけ押し出す物に使う）。splat の clear・source・lift は、始めの強さ
    /// </summary>
    void AddBurst(const FogSplat& splat, float seconds);

    /// <summary>
    /// 霧を静止の状態に戻す
    /// </summary>
    void Reset() { isFresh_ = true; }

    //=====================================
    //Getter
    //=====================================
    /// <summary>
    /// 霧の底の高さ（ワールドの Y）
    /// </summary>
    float GetGroundHeight() const;

private: //定数
    static constexpr size_t kPassCount = 5;  ///< FogSim.PS.hlsl のエントリポイントの数

private: //構造体
    struct Burst {
        FogSplat splat;
        float    seconds;    ///< 弱まり切るまでの秒数
        float    remaining;  ///< 残りの秒数
    };

private: //メンバー変数
    TPROPERTY(Edit, Tooltip = "窓の中心にする Actor。空なら、この Actor の位置に固定する")
    Tako::ActorRef target_;
    TPROPERTY(Edit, Tooltip = "霧を出す窓の一辺（m）。広げると、同じ格子で粗くなる", ClampMin = 4, Speed = 0.5)
    float          windowSize_         = 40.0f;
    TPROPERTY(Edit, Tooltip = "圧力を解く反復の回数。増やすと、押し出した霧が周りへ正しく逃げる（1 回が全画面の描画 1 回）", ClampMin = 1, ClampMax = 80)
    int32_t        pressureIterations_ = 40;
    TPROPERTY(Edit, Category = "Flow", Tooltip = "止まっているときに吹いている風の速さ（m/s）", ClampMin = 0, Speed = 0.01)
    float          windSpeed_          = 0.35f;
    TPROPERTY(Edit, Category = "Flow", Tooltip = "風の模様の細かさ（1 / m）", ClampMin = 0.01, Speed = 0.01)
    float          windScale_          = 0.08f;
    TPROPERTY(Edit, Category = "Flow", Tooltip = "乱れた流れが、風へ戻る速さ（1 秒あたり）", ClampMin = 0, Speed = 0.05)
    float          calm_               = 0.9f;
    TPROPERTY(Edit, Category = "Flow", Tooltip = "渦を強める強さ。0 だと、渦がすぐにぼやけて消える", ClampMin = 0, Speed = 0.5)
    float          swirl_              = 8.0f;
    TPROPERTY(Edit, Category = "Fog", Tooltip = "晴れた所の霧が、その場で湧いて戻る速さ（1 秒あたり）", ClampMin = 0, Speed = 0.01)
    float          recover_            = 0.12f;
    TPROPERTY(Edit, Category = "Fog", Tooltip = "晴れた所へ、周りの霧が流れ込む強さ", ClampMin = 0, Speed = 0.05)
    float          inflow_             = 0.5f;
    TPROPERTY(Edit, Category = "Fog", Tooltip = "持ち上げた霧が、落ちて収まる速さ（1 秒あたり）", ClampMin = 0, Speed = 0.05)
    float          liftDecay_          = 1.6f;
    TPROPERTY(Edit, Category = "Fog", Tooltip = "流されてずれた模様が、元の位置へ戻る速さ（1 秒あたり）", ClampMin = 0, Speed = 0.05)
    float          driftDecay_         = 0.5f;

    std::array<Tako::RenderTexture, 2>          flow_;                       ///< rg: 速度、b: 圧力、a: 発散。1 パスごとに、読む側と書く側を入れ替える
    std::array<Tako::RenderTexture, 2>          field_;                      ///< r: 霧の量、g: 1 − 持ち上げ、ba: 模様のずれ。Mesh へ渡す
    std::array<const Tako::Shader*, kPassCount> shaders_{};
    Tako::Object3d*                             object_          = nullptr;
    std::vector<FogSplat>                       splats_;
    std::vector<Burst>                          bursts_;
    Tako::Vector2                               origin_{};                   ///< 窓の最小の角（XZ）
    Tako::Vector2                               steppedOrigin_{};            ///< 最後に流れを進めたときの origin_
    float                                       steppedSize_     = 0.0f;     ///< 最後に流れを進めたときの windowSize_
    float                                       pendingTime_     = 0.0f;     ///< まだ流れに反映していない時間（秒）
    float                                       time_            = 0.0f;
    uint32_t                                    flowIndex_       = 0;        ///< 最後に書いた flow_
    uint32_t                                    fieldIndex_      = 0;        ///< 最後に書いた field_
    bool                                        isReady_         = false;    ///< テクスチャとシェーダーを用意できた
    bool                                        isFresh_         = true;     ///< 次は前の結果を使わず、静止の状態から進める
};
