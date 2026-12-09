#include "Plate.h"

#include <Actor.h>
#include <algorithm>
#include <BaseScene.h>
#include <cmath>

namespace {
    constexpr const char* kCoinPrefab = "Coin";
    constexpr const Tako::Vector3 kCoinSpawnOffset = { 0.f, 2.f, 0.f };
}

void Plate::EndPlay()
{
    // シーン終了時にアクターは破棄されるので、ポインタだけ捨てる
    coins_.clear();
}

void Plate::Add(float amount)
{
    if (amount <= 0.f) return;

    amount_ += amount;

    Spawn(static_cast<int>(std::ceil(amount)));
}

float Plate::Take(float amount)
{
    if (amount <= 0.f) return 0.f;

    const float taken = std::min(amount, amount_);
    amount_ -= taken;

    Despawn();

    return taken;
}

void Plate::Spawn(int count)
{
    const Tako::Vector3 position = GetOwner()->GetTransform().translate + kCoinSpawnOffset;

    for (int i = 0; i < count; ++i)
    {
        auto actor = GetOwner()->GetScene()->Spawn(kCoinPrefab);
        if (!actor) return;

        actor->GetTransform().translate = position;

        coins_.push_back(actor);
    }
}

void Plate::Despawn()
{
    while (!coins_.empty() && static_cast<float>(coins_.size()) > std::ceil(amount_))
    {
        coins_.front()->Destroy();
        coins_.erase(coins_.begin());
    }
}
