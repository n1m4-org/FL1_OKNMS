#pragma once
#include <array>
#include <optional>

#include "Script.h"

#include "ActorRef.h"
#include "Plate.h"

/// <summary>
/// かみさまが食べる動作
/// 指定したテンポで食べる。
/// </summary>
TCLASS()
class Eater : public Tako::Script {
    GENERATED_BODY()

    TPROPERTY(Edit, Required, ActorWith = "SatisfactionGauge")
    Tako::ActorRef gauge_;

    TPROPERTY(Edit)
    bool active_ = false;

    TPROPERTY(Edit, ClampMin = 0)
    uint32_t amount_ = 1;

    // ClampMin 0.05 秒 = BPM 1200 まで
    TPROPERTY(Edit, ClampMin = 0.05, Speed = 0.01, Tooltip = "Tempo/Interval(sec)")
    float interval_ = 1.f;

    TPROPERTY(Edit, Speed = 0.1)
    float percentMul = 1.f;

    static constexpr float kMinBpm = 0.1f;

    Plate* pPlate_ = nullptr;

    float elapsed_ = 0.f;

    uint32_t pends_ = 0;

    std::optional<float> slideTarget_;
    float slideFrom_ = 0.f;
    float slideTime_ = 1.f;
    float slideElapsed_ = 0.f;

    // 1 口食べたら立てる。ConsumeBite で読んだ側が下ろす
    bool bitten_ = false;

    // 続けて食べられなかった回数（食べられたら 0 に戻す）
    uint32_t missedBites_ = 0;

    bool suppress_ = false;
    float resumeInterval_ = 0.f;

    // 基準のテンポに足している BPM
    float additionalBpm_ = 0.f;

#ifdef TAKO_EDITOR
    // デバッグメニュー用（保存しない）
    float debugTargetBpm_ = 120.f;
    float debugSlideTime_ = 1.f;
    // BPM の移り変わりのグラフ（古い物から上書きする）
    std::array<float, 180> debugBpmHistory_{};
    size_t                 debugBpmHistoryHead_ = 0;
#endif

public: //メンバー関数

#ifdef TAKO_EDITOR
    bool DrawCustomImGui() override;
#endif

    void Tick(float deltaTime) override;

    void SetPlate(Plate* plate);

    void SetTempo(float sec, float time = 1.f);
    void SetTempoFromBpm(float bpm, float time = 1.f);

    /** @brief 基準のテンポに足しておく BPM を決める。憑依中は止めたまま、払われたら足した分で戻る */
    void SetAdditionalBpm(float bpm, float time = 1.f);

    /** @brief 食べる状態変更
     * @param active 食べるかbool
     */
    void Activate(bool active);

    bool IsSatisfied() const;

    // 食べる皿があり、賽銭が残っているか
    bool HasFood() const { return pPlate_ && pPlate_->HasOffering(); }

    void SetGaugeVisible(bool visible) const;

    void Suppress();
    void Release();

    /** @brief 前に読んでから 1 口食べていたら true を返し、印を下ろす（食べるアニメーション用） */
    bool ConsumeBite();

    /** @brief 続けて食べられなかった回数 */
    uint32_t GetMissedBites() const { return missedBites_; }

private:
    void Eat();

    void SlideTempo(float deltaTime);

    /** @brief 今のテンポに BPM を足す（負なら下げる） */
    void AddBpm(float bpm, float time);
};
