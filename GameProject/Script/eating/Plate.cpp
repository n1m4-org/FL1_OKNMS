#include "Plate.h"

#include <algorithm>
#include <cmath>

#include <Actor.h>
#include <BaseScene.h>
#include <RandomEngine.h>
#include <utility/GameLog.h>

namespace
{
    constexpr const char* kCoinPrefab = "Coin";
}

void Plate::BeginPlay()
{
    coins_.clear();
    coinTarget_ = 0;
}

void Plate::EndPlay()
{
    // シーン終了時にアクターは破棄されるので、参照だけ捨てる
    coins_.clear();
    coinTarget_ = 0;
}

void Plate::Tick([[maybe_unused]] float deltaTime)
{
    // 同じフレームに何枚も出すと重なって弾けるので、1 フレームに 1 枚
    if (coins_.size() < coinTarget_)
    {
        DropCoin();
    }

    // 古いコインから消す
    while (coinTarget_ < coins_.size())
    {
        RemoveOldestCoin();
    }
}

void Plate::Add(float amount)
{
    if (amount <= 0.f) return;

    amount_ += amount;

    // 出すのは Tick。ここでは枚数だけ増やす
    coinTarget_ += static_cast<size_t>(std::ceil(amount));
}

float Plate::Take(float amount)
{
    if (amount <= 0.f) return 0.f;

    const float taken = std::min(amount, amount_);
    amount_ -= taken;

    // 残りの量より多いコインは出しておかない。消すのは Tick
    const size_t remaining = static_cast<size_t>(std::ceil(amount_));
    if (remaining < coinTarget_)
    {
        coinTarget_ = remaining;
    }

    return taken;
}

void Plate::DropCoin()
{
    Tako::Actor* coin = GetOwner()->GetScene()->Spawn(kCoinPrefab);
    if (!coin)
    {
        GameLog::Error(*this, "The prefab \"{}\" is missing", kCoinPrefab);
        // 出せなかったときも数に入れる（毎フレーム出し直さない）
        coins_.push_back(Tako::ActorRef{});
        return;
    }

    const Tako::Vector2 offset = Tako::RandomEngine::GetInstance()->GetRandomPointInCircle(dropRadius_);
    coin->SetWorldPosition(GetOwner()->GetWorldPosition() + Tako::Vector3{ offset.x, dropHeight_, offset.y });

    coins_.push_back(Tako::ActorRef{ coin->GetId() });
}

void Plate::RemoveOldestCoin()
{
    if (coins_.empty()) return;

    // ほかで消されていても Resolve が nullptr を返すだけなので安全
    if (Tako::Actor* coin = GetOwner()->Resolve(coins_.front()))
    {
        coin->Destroy();
    }
    coins_.pop_front();
}
