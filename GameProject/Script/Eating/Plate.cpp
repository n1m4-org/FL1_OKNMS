#include "Plate.h"

#include <algorithm>
#include <cmath>

#include <Actor.h>
#include <BaseScene.h>
#include <RandomEngine.h>
#include <RigidbodyComponent.h>

#include "Source/system/EventListener.h"
#include <utility/GameLog.h>

namespace
{
    constexpr const char* kCoinPrefab = "Coin";
}

void Plate::BeginPlay()
{
    coins_.clear();

    subscription_ = EventListener::GetInstance()->Subscribe<Event::MiconSensorEvent>([this](const Event::MiconSensorEvent& event)
    {
        if (event.side == side_) amount_ += 1.f;
    });
}

void Plate::Tick([[maybe_unused]] float deltaTime)
{
    const size_t shownCount = static_cast<size_t>(std::ceil(amount_));

    // 同じフレームに何枚も出すと重なって弾けるので、1 フレームに 1 枚
    if (coins_.size() < shownCount)
    {
        DropCoin();
    }

    // 古いコインから消す
    const bool removesCoin = shownCount < coins_.size();
    while (shownCount < coins_.size())
    {
        if (Tako::Actor* coin = GetOwner()->Resolve(coins_.front()))
        {
            coin->Destroy();
        }
        coins_.pop_front();
    }
}

float Plate::Take(float amount)
{
    if (amount <= 0.f) return 0.f;

    const float taken = std::min(amount, amount_);
    amount_ -= taken;

    return taken;
}

void Plate::DropCoin()
{
    Tako::Actor* coin = GetOwner()->GetScene()->Spawn(kCoinPrefab);
    if (coin)
    {
        const Tako::Vector2 offset = Tako::RandomEngine::GetInstance()->GetRandomPointInCircle(dropRadius_);
        coin->GetTransform().translate = GetOwner()->GetWorldPosition() + Tako::Vector3{ offset.x, dropHeight_, offset.y };
    }
    else
    {
        GameLog::Error(*this, "The prefab \"{}\" is missing", kCoinPrefab);
    }

    // 出せなかったときも数に入れる（毎フレーム出し直さない）
    coins_.push_back(Tako::ActorRef{ coin ? coin->GetId() : 0 });
}
