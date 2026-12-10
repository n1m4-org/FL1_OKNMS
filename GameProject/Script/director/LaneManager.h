#pragma once

#include <ActorRef.h>
#include <array>
#include <memory>
#include <Script.h>

#include "Source/director/Lane.h"

/// <summary>
/// レーンの持ち主。シーンに 1 つ置き、ほかのスクリプトは ActorRef でここからレーンを引く。
/// レーンは Awake で作るので、ほかのスクリプトは BeginPlay から使える
/// </summary>
TCLASS(Order = -2)
class LaneManager : public Tako::Script
{
    GENERATED_BODY()

    TPROPERTY(Edit, Required, ActorWith = "Plate")
    Tako::ActorRef plateLeft_;

    TPROPERTY(Edit, Required, ActorWith = "Plate")
    Tako::ActorRef plateRight_;

    TPROPERTY(Edit, Speed = 0.1, Tooltip = "左のレーンで、かみさまが立って食べる位置")
    Tako::Vector3 leftLanePosition_ = { -5.0f, 0.0f, -20.0f };

    TPROPERTY(Edit, Speed = 0.1, Tooltip = "右のレーンで、かみさまが立って食べる位置")
    Tako::Vector3 rightLanePosition_ = { 5.0f, 0.0f, -20.0f };

public:
    using Lanes = std::array<std::unique_ptr<Lane>, static_cast<size_t>(Lane::Side::Count)>;

    void Awake() override;

    /// <summary>
    /// side のレーン。範囲外か、まだ作っていなければ nullptr
    /// </summary>
    Lane* FindBySide(Lane::Side side) const;

    /// <summary>
    /// 全部のレーン（Side の順）。要素が nullptr のこともある
    /// </summary>
    const Lanes& GetLanes() const { return lanes_; }

private:
    void SetupLane(Lane::Side side, const Tako::Vector3& position, const Tako::ActorRef& plateRef);

private:
    Lanes lanes_;
};
