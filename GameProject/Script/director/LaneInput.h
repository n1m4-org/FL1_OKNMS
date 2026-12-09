#pragma once
#include <ActorRef.h>
#include <Script.h>

#include "LaneManager.h"

/// <summary>
/// 受け取った入力を、指定されたレーンに届ける。
/// </summary>
TCLASS()
class LaneInput : public Tako::Script
{
    GENERATED_BODY()

    TPROPERTY(Edit, Required, ActorWith = "LaneManager")
    Tako::ActorRef laneManager_;

    LaneManager* pManager_ = nullptr;

public:
    void BeginPlay() override;
    void EndPlay() override;

#ifdef TAKO_EDITOR
    bool DrawCustomImGui() override;
#endif

    void Deliver(Lane::Side side, uint16_t amount = 1) const;
};
