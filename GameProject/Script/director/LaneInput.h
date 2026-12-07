#pragma once
#include <optional>
#include <system/EventSubscription.h>

#include <ActorRef.h>
#include <Script.h>

#include "LaneManager.h"

/// <summary>
/// 外から来た入力イベントを「どのレーンへの入力か」に読み替えて、レーンに届ける。
/// </summary>
TCLASS()
class LaneInput : public Tako::Script
{
    GENERATED_BODY()

    TPROPERTY(Edit, Required, ActorWith = "LaneManager")
    Tako::ActorRef laneManager_;

    float amount_ = 1.f;

    LaneManager* pManager_ = nullptr;

    std::optional<EventSubscription> subscription_;

public:
    void BeginPlay() override;
    void EndPlay() override;

#ifdef TAKO_EDITOR
    bool DrawCustomImGui() override;
#endif

    void Deliver(Lane::Side side) const;
};
