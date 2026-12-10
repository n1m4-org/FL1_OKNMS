#pragma once
#include <ActorRef.h>
#include <Script.h>

#include <optional>

#include <system/EventListener.h>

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

    // 入力を受け付けるか。開始演出が終わる（GameStart）まで、とタイムアップの後は受け付けない
    bool accepting_ = false;
    std::optional<EventSubscription> ssGameStart_;
    std::optional<EventSubscription> ssTimeUp_;

public:
    void BeginPlay() override;
    void EndPlay() override;

#ifdef TAKO_EDITOR
    bool DrawCustomImGui() override;
#endif

    void Deliver(Lane::Side side, uint32_t amount = 1) const;
};
