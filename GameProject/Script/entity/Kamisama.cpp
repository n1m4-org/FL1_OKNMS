#include "Kamisama.h"

#include <Actor.h>
#include <MeshComponent.h>
#include <Model.h>
#include <Object3d.h>
#include <RandomEngine.h>
#include <utility/Sound.h>

#include <algorithm>
#include <cmath>

#include "Source/event/KamisamaEvent.h"
#include "Source/event/ScoreEvent.h"
#include "Source/system/EventListener.h"

using  namespace Tako;

void Kamisama::Tick(float deltaTime)
{
    OnUpdate(state_, deltaTime);
    ApplyAnimation();
}

void Kamisama::Initialize(const Tako::Vector3& initPos, const Tako::Vector3& wanderMin, const Tako::Vector3& wanderMax)
{
    wanderMin_ = wanderMin;
    wanderMax_ = wanderMax;

    pEater_ = GetOwner()->GetScript<Eater>();

    GetOwner()->GetTransform().translate = initPos;

    OnEnter(State::Wandering);
}

void Kamisama::BeginExit()
{
    if (state_ == State::Exiting || state_ == State::Exited) return;

    ChangeState(State::Exiting);
}

void Kamisama::AttachToLane(const Tako::Vector3& target, Plate* plate)
{
    // レーンを割り当て移動を開始する
    targetPosition_= target;
    targetPosition_.y = GetOwner()->GetTransform().translate.y; // Y座標は現在の位置を維持

    if (pEater_) pEater_->SetPlate(plate);
    pPlate_ = plate;

    ChangeState(State::Moving);
}

bool Kamisama::Possess()
{
    if (state_ != State::Eating) return false;

    ChangeState(State::Possessed);

    return true;
}

void Kamisama::Exorcise()
{
    if (state_ != State::Possessed) return;
    if (pEater_)
    {
        pEater_->Release();
        pEater_->SetGaugeVisible(true);
    }
    ChangeState(State::Eating);
}

void Kamisama::OnEnter(State state)
{
    switch (state)
    {
        case Kamisama::State::Wandering:
            EnterWandering();
            break;
        case Kamisama::State::Moving:
            EnterMoving();
            break;
        case Kamisama::State::Eating:
            EnterEating();
            break;
        case State::Possessed:
            EnterPossessed();
            break;
        case Kamisama::State::Exiting:
            EnterExiting();
            break;
        case Kamisama::State::Exited:
        default:
            break;
    }
}

void Kamisama::OnUpdate(State state, float deltaTime)
{
    switch (state)
    {
        case State::Wandering:
            UpdateWandering(deltaTime);
            break;
        case State::Moving:
            UpdateMoving(deltaTime);
            break;
        case State::Eating:
            UpdateEating();
            break;
        case State::Possessed:
            UpdatePossessed();
            break;
        case State::Exiting:
            UpdateExiting(deltaTime);
            break;
        case State::Exited:
            // 何もしない
            break;
    }
}

void Kamisama::ChangeState(State newState)
{
    state_ = newState;
    OnEnter(state_);
}

void Kamisama::EnterWandering()
{
    wanderStartPosition_= GetOwner()->GetTransform().translate;
    wanderTarget_ = SelectWanderTarget();

    if (pEater_) pEater_->SetGaugeVisible(false);
    PlayAnimation(walkAnimation_);
}

void Kamisama::UpdateWandering(float deltaTime)
{
    Tako::Vector3& translate = GetOwner()->GetTransform().translate;

    // 徘徊先に到達したかどうかを判定するための閾値
    static const float kWanderThreshold = 0.5f;

    // 閾値を超えたら新しい徘徊先を選択
    if ((translate - wanderTarget_).Length() < kWanderThreshold)
    {
        // 徘徊先に到達したら新しい徘徊先を選択
        wanderStartPosition_= translate;
        PlayAnimation(idleAnimation_);  // 立ち止まって待つ
        // wanderWaitStateを用意するのを検討
        if (wanderWaitElapsed_ == 0.0f)// 初回の待機時間を設定
            wanderWaitTime_ = RandomEngine::GetInstance()->GetFloat(std::min(wanderWaitTimeMin_, wanderWaitTimeMax_), std::max(wanderWaitTimeMin_, wanderWaitTimeMax_)); // 最小と最大の間のランダムな待機時間
        wanderWaitElapsed_ += deltaTime;
        if (wanderWaitTime_ > wanderWaitElapsed_)
        {
            return; // 待機時間が経過していない場合は処理を終了
        }
        wanderWaitElapsed_ = 0.0f;
        wanderTarget_ = SelectWanderTarget();
        return;
    }

    // 通常の徘徊処理
    Tako::Vector3 direction = wanderTarget_ - wanderStartPosition_;
    direction = direction.Normalize();

    Tako::Vector3 newPos = translate + direction * (wanderSpeed_ * deltaTime);

    translate = newPos;
    PlayAnimation(walkAnimation_);
    FaceDirection(direction);
}

Tako::Vector3 Kamisama::SelectWanderTarget() const
{
    auto randomEngine = RandomEngine::GetInstance();

    Tako::Vector3 target;
    target.x = randomEngine->GetFloat((std::min)(wanderMin_.x, wanderMax_.x), (std::max)(wanderMin_.x, wanderMax_.x));
    target.y = GetOwner()->GetTransform().translate.y; // 現在のY座標を維持
    target.z = randomEngine->GetFloat((std::min)(wanderMin_.z, wanderMax_.z), (std::max)(wanderMin_.z, wanderMax_.z));

    return target;
}

void Kamisama::EnterMoving()
{
    // 移動状態に変更
    startPosition_= GetOwner()->GetTransform().translate;
    moveElapsed_ = 0.0f;
    if (pEater_) pEater_->SetGaugeVisible(true);
    PlayAnimation(walkAnimation_);
    Sound::Play(GetOwner(), "kamisama_Notice");
}

void Kamisama::UpdateMoving(float deltaTime)
{
    // レーンに向かって移動
    moveElapsed_ += deltaTime;

    float t = moveElapsed_ / moveDuration_;
    t = std::clamp(t, 0.0f, 1.0f);

    Tako::Vector3 newPos = Tako::Vector3::Lerp(startPosition_, targetPosition_, t);

    Tako::Vector3 direction = targetPosition_ - startPosition_;
    direction = direction.Normalize();
    FaceDirection(direction);

    GetOwner()->GetTransform().translate = newPos;

    if (t >= 1.0f)
    {
        ChangeState(State::Eating);
    }

}

void Kamisama::EnterEating()
{
    // 1 口目を食べるまでは待つ。eatは食べた瞬間だけ流す
    PlayAnimation(idleAnimation_);
    if (!pEater_)
        return;
    pEater_->ConsumeBite();   // bittenフラグのリセット
    pEater_->Activate(true);
    FaceDirection(Tako::Vector3(0, 0, -1.f));

}

void Kamisama::UpdateEating()
{
    if (!pEater_) return;

    ApplyPlateTempo();

    // 1口食べたらeatを頭から流す（前のeatがまだ途中でも流し直す）。
    // 皿に賽銭がなければ食べられず印も立たないので、idle のまま待つ
    if (pEater_->ConsumeBite())
    {
        PlayAnimation(eatAnimation_, true);
        return;
    }

    // eat を流し終えたら、次の1口まで待つ
    if (desiredAnimation_ == eatAnimation_)
    {
        const Tako::Model* model = GetModel();
        if (!model || model->IsAnimationFinished(eatAnimation_))
        {
            PlayAnimation(idleAnimation_);
        }
    }
}

void Kamisama::EnterExiting()
{
    // 満足したかで反応を変える（食べるのを止める前に調べる）
    const bool satisfied = pEater_ && pEater_->IsSatisfied();
    PlayAnimation(satisfied?goodAnimation_:badAnimation_);
    Sound::Play(GetOwner(), satisfied ? "kamisama_Good" : "kamisama_Bad");
    exitReactionElapsed_ = 0.0f;

    if (satisfied)
    {
        // good：上へ飛んでいく
        exitDelay_    = goodExitDelay_;
        exitVelocity_ = { 0.0f, goodExitSpeed_, 0.0f };

        Event::ScoreAction event;
        event.action = PointAction::SatisfiedGod;
        EventListener::GetInstance()->Publish(event);
    }
    else
    {
        // bad：レーンの外側へはける（左のレーンなら左、右のレーンなら右）
        const float side = GetOwner()->GetTransform().translate.x < 0.0f?-1.0f:1.0f;
        exitDelay_    = badExitDelay_;
        exitVelocity_ = { side * badExitSpeed_, 0.0f, 0.0f };
        // はけていく方向を向く
        FaceDirection(exitVelocity_);

        // 怒って帰るときは知らせる（スコアはなし、コンボはリセット）。
        // ここでは状態がもう Exiting なので、IsAngry ではなく回数を直接見る
        const bool angry = pEater_ && angryMissedBites_ <= pEater_->GetMissedBites();
        if (angry)
        {
            EventListener::GetInstance()->Publish(Event::KamisamaAngry{});
        }
    }

    pPlate_ = nullptr;

    if (!pEater_) return;
    pEater_->Activate(false);
    pEater_->SetPlate(nullptr);
    pEater_->SetAdditionalBpm(0.f);
}

void Kamisama::UpdateExiting(float deltaTime)
{
    // 退場中の処理
    // 退場したら ChangeState(State::Exited) を呼び出す

    // bad or goodのアニメーションを再生
    // 数秒留まらせる
    exitReactionElapsed_ += deltaTime;
    if (exitReactionElapsed_ < exitDelay_)
    {
        return;
    }

    // velocityで動かして画面外に出す
    GetOwner()->GetTransform().translate += exitVelocity_ * deltaTime;

    if (exitDelay_ + exitMoveTime_ <= exitReactionElapsed_)
    {
        ChangeState(State::Exited);
    }
}

void Kamisama::EnterPossessed()
{
    PlayAnimation(idleAnimation_);

    if (!pEater_) return;

    pEater_->Suppress();
    pEater_->SetGaugeVisible(false);
}

void Kamisama::UpdatePossessed()
{
}

void Kamisama::ApplyPlateTempo()
{
    if (!pPlate_ || !pEater_) return;

    const uint32_t steps = std::min(pPlate_->GetAmount() / coinsPerTempoStep_, maxTempoSteps_);
    pEater_->SetAdditionalBpm(static_cast<float>(steps) * bpmPerTempoStep_);
}

void Kamisama::FaceDirection(const Tako::Vector3& direction)
{
    // 向いている方向に正面向ける
    if (direction.x == 0.0f && direction.z == 0.0f)
        return;   // 止まっているときは変えない

    GetOwner()->GetTransform().rotate.y = std::atan2(direction.x, direction.z);
}
void Kamisama::PlayAnimation(const std::string& name, bool restart)
{
    desiredAnimation_ = name;
    restartAnimation_ = restartAnimation_ || restart;
}

void Kamisama::ApplyAnimation()
{
    Tako::Model* model = GetModel();
    if (!model || !model->HasAnimation() || desiredAnimation_.empty())
    {
        return;
    }

    float speed = 1.0f;
    if (state_ == State::Possessed)
    {
        speed = possessedAnimationSpeed_;
    }
    else if (desiredAnimation_ == eatAnimation_)
    {
        speed = eatAnimationSpeed_;
    }
    model->SetAnimationSpeed(speed);

    // モデルが読み直されたら、ループの設定からやり直す
    if (model != appliedModel_) 
    {
        // eat / good / bad は 1 回だけ流す（それ以外はエンジンの既定どおりループ）
        model->SetAnimationLoop(eatAnimation_, false);
        model->SetAnimationLoop(goodAnimation_, false);
        model->SetAnimationLoop(badAnimation_, false);
        // 読み直したモデルは名前順で先頭の動きになっているので、すぐ切り替える
        model->SetAnimation(desiredAnimation_);
        appliedModel_     = model;
        appliedAnimation_ = desiredAnimation_;
        restartAnimation_ = false;
        return;
    }

    if (appliedAnimation_ == desiredAnimation_)
    {
        // 同じ動きを頭から流し直す（切り替え時間つきの SetAnimation は同じ名前だと何もしないので、こちらを使う）
        if (restartAnimation_)
        {
            model->SetAnimation(desiredAnimation_);
            restartAnimation_ = false;
        }
        return;
    }
    // 前の動きから少しずつ移る（再生時間も頭に戻る）
    model->SetAnimation(desiredAnimation_, animationBlendTime_);
    appliedAnimation_ = desiredAnimation_;
    restartAnimation_ = false;
}

Tako::Model* Kamisama::GetModel() const
{
    auto* mesh = GetOwner()->GetComponent<Tako::MeshComponent>();
    Tako::Object3d* object = mesh?mesh->GetObject3d():nullptr;
    return object?object->GetModel():nullptr;
}
