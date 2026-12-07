#include "Akuryo.h"

#include <Actor.h>

#include <algorithm>

#include "Source/director/Lane.h"
#include "Script/entity/Kamisama.h"

void Akuryo::Tick(float deltaTime)
{
    switch (state_)
    {
        case State::Approaching:
            UpdateApproaching(deltaTime);
            break;
        case State::Waiting:
        case State::Possessed:
        case State::Defeated:
        default:
            break;
    }
}

void Akuryo::Initialize(const Tako::Vector3& position)
{
    GetOwner()->GetTransform().translate = position;

    hp_ = maxHp_;
    pLane_ = nullptr;
    state_ = State::Waiting;
}

void Akuryo::BeginApproach(Lane* lane)
{
    if (state_ != State::Waiting || !lane) return;

    pLane_ = lane;
    approachFrom_ = GetOwner()->GetTransform().translate;
    approachElapsed_ = 0.0f;
    state_ = State::Approaching;
}

void Akuryo::TakeDamage()
{
    if (state_ != State::Possessed) return;

    --hp_;
    if (hp_ > 0) return;

    // 憑りつかれたかみさまは満足できず退場しないので、ここでもレーンに居る
    if (Kamisama* pKamisama = pLane_ ? pLane_->GetKamisama() : nullptr)
    {
        pKamisama->Exorcise();
    }
    state_ = State::Defeated;
}

void Akuryo::UpdateApproaching(float deltaTime)
{
    // 相手が退場し始めた等で、Eating のかみさまが居なくなったら次を待つ
    Kamisama* pKamisama = pLane_ ? pLane_->GetKamisama() : nullptr;
    if (!pKamisama || !pKamisama->IsEating())
    {
        ReturnToWaiting();
        return;
    }

    approachElapsed_ += deltaTime;

    const float t = std::clamp(approachElapsed_ / approachDuration_, 0.0f, 1.0f);
    const Tako::Vector3 target = pLane_->GetPosition() + possessOffset_;

    GetOwner()->GetTransform().translate = Tako::Vector3::Lerp(approachFrom_, target, t);

    if (t < 1.0f) return;

    if (pKamisama->Possess())
    {
        state_ = State::Possessed;
    }
    else
    {
        ReturnToWaiting();
    }
}

void Akuryo::ReturnToWaiting()
{
    pLane_ = nullptr;
    state_ = State::Waiting;
}
