#pragma once

#include <Script.h>
#include <Vector3.h>

#include <string>

#include "eating/Eater.h"

class Plate;

namespace Tako
{
    class Model;
}

/// <summary>
/// かみさま。徘徊し、レーンを割り当てられるとそこへ移動する。
/// 種類ごとにプレハブ（Kamisama1〜3.prefab.json）があり、モデル・大きさ・色・歩く速さはそこで決める
/// </summary>
TCLASS()
class Kamisama : public Tako::Script
{
    GENERATED_BODY()

private:
    // state 徘徊中/移動中/食事中/退場中/退場済
    enum class State
    {
        Wandering,
        Moving,
        Eating,
        Possessed,
        Exiting,
        Exited
    };

public:
    void Tick(float deltaTime) override;

    /// <summary>
    /// 出現位置を決めて徘徊を始める。Spawn した直後に呼ぶ
    /// </summary>
    // wanderMin / wanderMax は徘徊する範囲（x, z だけ使う）。KamisamaDirector のインスペクターで決める
    void Initialize(const Tako::Vector3& initPos, const Tako::Vector3& wanderMin, const Tako::Vector3& wanderMax);

    void BeginExit();

    void AttachToLane(const Tako::Vector3& target, Plate* plate);

    bool Possess();
    void Exorcise();

    bool IsAttachedToLane() const { return state_ == State::Moving || state_ == State::Eating || state_ == State::Possessed; }

    bool IsWandering() const { return state_ == State::Wandering; }
    bool IsExited() const { return state_ == State::Exited; }
    bool IsEating() const { return state_ == State::Eating; }
    bool IsSatisfied() const { return state_ == State::Eating && pEater_ && pEater_->IsSatisfied(); }
    // 賽銭がなく、続けて angryMissedBites_ 回食べられなかった
    bool IsAngry() const { return state_ == State::Eating && pEater_ && angryMissedBites_ > 0 && angryMissedBites_ <= pEater_->GetMissedBites(); }
    bool IsPossessed() const { return state_ == State::Possessed; }

private:

    void OnEnter(State state);
    void OnUpdate(State state, float deltaTime);

    void ChangeState(State newState);

    void EnterWandering();
    void UpdateWandering(float deltaTime);

    Tako::Vector3 SelectWanderTarget() const;

    void EnterMoving();
    void UpdateMoving(float deltaTime);

    void EnterEating();
    void UpdateEating();

    void EnterExiting();
    void UpdateExiting(float deltaTime);

    void FaceDirection(const Tako::Vector3& direction);

    // 次のアニメーションを決める
    // restart が true なら、同じ動きでも頭から流し直す
    void PlayAnimation(const std::string& name, bool restart = false);

    void ApplyAnimation();

    Tako::Model* GetModel() const;

    void EnterPossessed();
    void UpdatePossessed();

    // 皿の枚数の段階が変わったら、食べるテンポを上げ下げする
    void ApplyPlateTempo();

private:

    State state_ = State::Wandering;

    /// 徘徊中のパラメータ
    // 徘徊前の位置
    Tako::Vector3 wanderStartPosition_ = {};
    // 徘徊先の位置
    Tako::Vector3 wanderTarget_ = {};
    // 徘徊する範囲（Initialize で受け取る）
    Tako::Vector3 wanderMin_ = { -30.0f, 0.0f, -10.0f };
    Tako::Vector3 wanderMax_ = { 30.0f, 0.0f, 20.0f };
    // 移動の速さ（神様ごとにプレハブで変える）
    TPROPERTY(Edit, ClampMin = 0, Speed = 0.1, Tooltip = "徘徊するときの歩く速さ")
    float wanderSpeed_ = 1.0f;
    // 徘徊先に着いてから、次の徘徊を始めるまで立ち止まる時間（この範囲からランダム）
    TPROPERTY(Edit, ClampMin = 0, Speed = 0.1, Tooltip = "徘徊中に立ち止まる時間の最小（秒）")
    float wanderWaitTimeMin_ = 2.0f;
    TPROPERTY(Edit, ClampMin = 0, Speed = 0.1, Tooltip = "徘徊中に立ち止まる時間の最大（秒）")
    float wanderWaitTimeMax_ = 5.0f;
    // 今回立ち止まる時間
    float wanderWaitTime_ = 1.0f;
    float wanderWaitElapsed_ = 0.0f;

    /// 移動中のパラメータ
    // 移動前の位置
    Tako::Vector3 startPosition_ = {};
    // 移動先
    Tako::Vector3 targetPosition_ = {};
    // 移動時間
    TPROPERTY(Edit, ClampMin = 0.05, Speed = 0.1, Tooltip = "レーンへ向かうのにかける時間（秒）")
    float moveDuration_ = 2.0f;
    float moveElapsed_ = 0.0f;

    /// レーニング中のパラメータ
    // 
    Eater* pEater_ = nullptr;

    Plate* pPlate_ = nullptr;

    TPROPERTY(Edit, ClampMin = 1, Tooltip = "テンポを 1 段階上げる皿の枚数")
    uint32_t coinsPerTempoStep_ = 10;

    TPROPERTY(Edit, Speed = 0.5, Tooltip = "1 段階で上げる BPM")
    float bpmPerTempoStep_ = 10.f;

    TPROPERTY(Edit, ClampMin = 0, Tooltip = "テンポを上げる段階の上限")
    uint32_t maxTempoSteps_ = 3;

    // モデルファイルごとにアニメーション名が異なるため個別で設定
    TPROPERTY(Edit) std::string idleAnimation_ = "idle";
    TPROPERTY(Edit) std::string walkAnimation_ = "walk";
    TPROPERTY(Edit) std::string eatAnimation_  = "eat";
    TPROPERTY(Edit) std::string goodAnimation_ = "good";
    TPROPERTY(Edit) std::string badAnimation_  = "bad";

    TPROPERTY(Edit, ClampMin = 1, Tooltip = "賽銭がなくて続けてこの回数食べられないと、怒って帰る")
    uint32_t angryMissedBites_ = 3;

    TPROPERTY(Edit, ClampMin = 0, Speed = 0.01, Tooltip = "アニメーションを切り替えるときに、前の動きから移る時間（秒）。0 で一瞬で切り替わる")
    float animationBlendTime_ = 0.1f;

    TPROPERTY(Edit, ClampMin = 0, Speed = 0.01, Tooltip = "eat の再生速度（1 が通常。小さいほどゆっくり）")
    float eatAnimationSpeed_ = 1.0f;

    TPROPERTY(Edit, ClampMin = 0, Speed = 0.01, Tooltip = "憑依中の再生速度")
    float possessedAnimationSpeed_ = 0.5f;

    /// アニメーションの状態
    // 流したいアニメーション
    std::string desiredAnimation_;
    // 最後にモデルへ渡したアニメーションとモデル（モデルが読み直されたら渡し直す）
    std::string appliedAnimation_;
    const Tako::Model* appliedModel_ = nullptr;
    // 同じ動きでも頭から流し直す（eat を 1 口ごとに流すため）
    bool restartAnimation_ = false;
    /// 退場のパラメータ（神様ごとにプレハブで変える）
    TPROPERTY(Edit, ClampMin = 0, Speed = 0.05, Tooltip = "good（満足）を流し始めてから、上へ動かし始めるまでの時間（秒）")
    float goodExitDelay_ = 0.5f;
    TPROPERTY(Edit, ClampMin = 0, Speed = 0.1, Tooltip = "good（満足）で上へ飛んでいく速さ")
    float goodExitSpeed_ = 20.0f;
    TPROPERTY(Edit, ClampMin = 0, Speed = 0.05, Tooltip = "bad（不満）を流し始めてから、横へ動かし始めるまでの時間（秒）")
    float badExitDelay_ = 0.5f;
    TPROPERTY(Edit, ClampMin = 0, Speed = 0.1, Tooltip = "bad（不満）でレーンの外側へはける速さ")
    float badExitSpeed_ = 10.0f;
    TPROPERTY(Edit, ClampMin = 0, Speed = 0.1, Tooltip = "動き始めてから消えるまでの時間（秒）。画面外に出きる長さにする")
    float exitMoveTime_ = 2.0f;

    // 退場の反応（good / bad）を流し始めてからの時間
    float exitReactionElapsed_ = 0.0f;
    // 今回の退場で使う待ち時間と速度（EnterExiting で good / bad から決める）
    float exitDelay_ = 0.0f;
    Tako::Vector3 exitVelocity_ = {};
};
