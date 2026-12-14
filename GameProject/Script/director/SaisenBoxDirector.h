#pragma once

#include <ActorRef.h>
#include <array>
#include <Script.h>
#include <optional>

#include <Source/system/EventListener.h>
#include <Source/system/Microcontroller/MiconMessage.h>

class LaneInput;

TCLASS()
class SaisenBoxDirector : public Tako::Script
{
    GENERATED_BODY()

    struct LaneInfo
    {
        bool active = false;
        float elapsed = 0.f;
        uint32_t sendCount = 0;
    };

public:
    void BeginPlay() override;
    void EndPlay() override;

    void Tick(float deltaTime) override;

private:
    void OnSensorOn(const Event::MiconSensorOnEvent& event);
    void OnSensorOff(const Event::MiconSensorOffEvent& event);

    void Update(MiconIrSide side, LaneInfo& info, float deltaTime);
    void Send(MiconIrSide side, uint32_t amount) const;

private:
    TPROPERTY(Edit, ClampMin = 1, Tooltip = "この長さ（ms）ごとに 1 枚と数える")
    uint32_t estimateIntervalMs_ = 90;

    TPROPERTY(Edit, ClampMin = 1, Tooltip = "1 回の ON で数える最大の枚数")
    uint32_t estimateMaxCount_ = 10;

    TPROPERTY(Edit, Required, ActorWith = "LaneInput")
    Tako::ActorRef laneInput_;

    LaneInput* pLaneInput_ = nullptr;

    std::optional<EventSubscription> onSubscription_;
    std::optional<EventSubscription> offSubscription_;

    std::array<LaneInfo, 2> infos_{};
};
