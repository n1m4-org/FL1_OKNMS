#pragma once

#include <Script.h>
#include <Vector3.h>
#include <Vector4.h>

class Lane;

/// <summary>
/// 悪霊。レーンの間に出て、LaneManagerが決めたレーンのかみさまへ憑りつく
/// </summary>
TCLASS()
class Akuryo : public Tako::Script
{
    GENERATED_BODY()
public:
    enum class State{
        Waiting,
        Approaching,
        // 憑依
        Possessed,
        Defeated
    };

private:
    TPROPERTY(Edit, ClampMin = 1, Tooltip = "耐久力(HP)")
    int32_t maxHp_ = 3;

    TPROPERTY(Edit, ClampMin = 0.1, Speed = 0.05, Tooltip = "相手のかみさまへ向かう時間（秒）")
    float approachDuration_ = 1.5f;

    TPROPERTY(Edit, Speed = 0.1, Tooltip = "レーンからのオフセット")
    Tako::Vector3 possessOffset_ = { 0.0f, 4.0f, 0.0f };

    TPROPERTY(Edit, ClampMin = 0, Speed = 0.01, Tooltip = "ダメージ変色時間")
    float damageFlashTime_ = 0.2f;

    TPROPERTY(Edit, Tooltip = "ダメージ色")
    Tako::Vector4 damageColor_ = { 1.0f, 0.0f, 0.0f, 1.0f };

    static constexpr float kTiltAngle  = 0.2f;
    static constexpr float kTiltSwings = 2.0f;

    State state_ = State::Waiting;

    Lane* pLane_ = nullptr;

    int32_t hp_ = 0;

    // 移動中のパラメータ
    Tako::Vector3 approachFrom_ = {};
    float approachElapsed_ = 0.0f;

    float damageRemaining_ = 0.0f;

public:
    void Tick(float deltaTime) override;

    void Initialize(const Tako::Vector3& position);

    void BeginApproach(Lane* lane);

    void TakeDamage();

    bool IsWaiting() const { return state_ == State::Waiting; }
    bool IsPossessed() const { return state_ == State::Possessed; }
    bool IsDefeated() const { return state_ == State::Defeated; }

    Lane* GetLane() const { return pLane_; }

private:
    void UpdateApproaching(float deltaTime);

    void ReturnToWaiting();

    void StartDamageEffect();
    void UpdateDamageEffect(float deltaTime);
    void EndDamageEffect();
    void SetColor(const Tako::Vector4& color);
};
