#include "Akuryo.h"

#include <Actor.h>
#include <utility/Sound.h>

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
    Sound::PlayOneShot(GetOwner(), "SE_EvilHit");
    if (hp_ > 0) return;

    state_ = State::Defeated;
    Sound::Play(GetOwner(), "SE_EvilDisappear");

    if (!pLane_) return;

    // 憑りつかれたかみさまは満足できず退場しないので、ここでもレーンに居る
    if (Kamisama* pKamisama = pLane_->GetKamisama())
    {
        pKamisama->Exorcise();
    }
}

void Akuryo::UpdateApproaching(float deltaTime)
{
    if (!pLane_)
    {
        ReturnToWaiting();
        return;
    }

    // 相手が退場し始めた等で、Eating のかみさまが居なくなったら次を待つ
    Kamisama* pKamisama = pLane_->GetKamisama();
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

    // かみさまに憑りつく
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
