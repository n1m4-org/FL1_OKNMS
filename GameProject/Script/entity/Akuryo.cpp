#include "Akuryo.h"

#include <Actor.h>
#include <MeshComponent.h>
#include <Object3d.h>
#include <utility/Sound.h>

#include <algorithm>
#include <cmath>
#include <numbers>

#include "Source/director/Lane.h"
#include "Script/entity/Kamisama.h"

void Akuryo::Tick(float deltaTime)
{
    UpdateDamageEffect(deltaTime);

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
    StartDamageEffect();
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

void Akuryo::StartDamageEffect()
{
    if (damageFlashTime_ <= 0.0f) return;

    damageRemaining_ = damageFlashTime_;
    SetColor(damageColor_);
}

void Akuryo::UpdateDamageEffect(float deltaTime)
{
    if (damageRemaining_ <= 0.0f) return;

    damageRemaining_ -= deltaTime;
    if (damageRemaining_ <= 0.0f)
    {
        EndDamageEffect();
        return;
    }

    // 左右に揺れながら、だんだん小さくなる
    const float progress = 1.0f - damageRemaining_ / damageFlashTime_;
    const float swing = std::sin(progress * kTiltSwings * 2.0f * std::numbers::pi_v<float>);
    GetOwner()->GetTransform().rotate.z = swing * kTiltAngle * (1.0f - progress);
}

void Akuryo::EndDamageEffect()
{
    damageRemaining_ = 0.0f;
    GetOwner()->GetTransform().rotate.z = 0.0f;
    SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });
}

void Akuryo::SetColor(const Tako::Vector4& color)
{
    auto* mesh = GetOwner()->GetComponent<Tako::MeshComponent>();
    if (!mesh) return;

    Tako::Object3d* object = mesh->GetObject3d();
    if (!object) return;

    object->SetMaterialColor(color);
}
