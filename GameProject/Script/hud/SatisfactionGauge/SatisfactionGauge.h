#pragma once
#include <chrono>
#include <memory>
#include <string>

#include "Script.h"

namespace Tako { class MeshComponent; class Model; }

/// <summary>
/// 満足度ゲージ
/// </summary>
TCLASS(Requires = "MeshComponent")
class SatisfactionGauge : public Tako::Script
{
    GENERATED_BODY()

    static constexpr float kMaxAngle_ = 270.f;
    // 光輪の真上。+X を 0 として +Z へ回る向き
    static constexpr float kCenterAngle_ = 90.f;
    static constexpr uint32_t kSegments_ = 64;

    TPROPERTY(Edit, Tooltip = "テクスチャ")
    std::string texture_ = "kamisamaGauge.png";

    float denominator = 0.f;
    float fraction_ = 0.f;

    // メッシュ再生成は 次のTickまで遅延させる
    bool isGaugeDirty_ = false;

    float percentage_ = 0.f;

    std::chrono::system_clock::time_point start_;
    float decay_ = 0.f;
    float decayInterval_ = 1.f;

#ifdef TAKO_EDITOR
    float chargeBuf_ = 0.f;
    float reduceBuf_ = 0.f;
    float decayBuf_ = 0.f;
    float intervalBuf_ = 0.f;
#endif

public:
    void BeginPlay() override;
    void Tick(float deltaTime) override;

#ifdef TAKO_EDITOR
    /// <summary>
    /// ゲージの調整（Inspector に出る）。位置と大きさは Actor の Transform、色は Mesh の Rendering で変える
    /// </summary>
    bool DrawCustomImGui() override;
#endif

    /** @brief パーセントを追加する
      * @param value
      */
    void Charge(float value);

    /** @brief パーセントを減らす
     * @param value
     */
    void Reduce(float value);

    /** @brief 自動で減る値の設定
     * @param value 値
     * @param interval 間隔
     */
    void SetDecay(float value, float interval);

    bool IsFull() const;

private:
    void RebuildGauge();
    std::unique_ptr<Tako::Model> CreateGaugeModel() const;
    void Decay();
    void Apply(float delta);
};
