#include "LaneManager.h"

#include <Actor.h>
#include <utility/GameLog.h>

#include "eating/Plate.h"

namespace
{
    // レーンの位置（かみさまが移動する先）
    constexpr Tako::Vector3 kLeftLanePos  = { -5.0f, 0.0f, -20.0f };
    constexpr Tako::Vector3 kRightLanePos = {  5.0f, 0.0f, -20.0f };
}

void LaneManager::Awake()
{
    lanes_ = {};

    SetupLane(Lane::Side::Left,  kLeftLanePos,  plateLeft_);
    SetupLane(Lane::Side::Right, kRightLanePos, plateRight_);
}

Lane* LaneManager::FindBySide(Lane::Side side) const
{
    if (side >= Lane::Side::Count) return nullptr;

    return lanes_[static_cast<size_t>(side)].get();
}

void LaneManager::SetupLane(Lane::Side side, const Tako::Vector3& position, const Tako::ActorRef& plateRef)
{
    Tako::Actor* actor = GetOwner()->Resolve(plateRef);
    if (!actor)
    {
        GameLog::Error(*this, "Plate is not set for lane {}", static_cast<int>(side));
        return;
    }
    Plate* plate = actor->GetScript<Plate>();
    if (!plate)
    {
        GameLog::Error(*this, "Plate script is missing for lane {}", static_cast<int>(side));
        return;
    }

    // Play をやり直しても、作り直して上書きする
    auto& lane = lanes_[static_cast<size_t>(side)];
    lane = std::make_unique<Lane>();
    lane->Initialize(position, plate, side);
}
