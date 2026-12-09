#pragma once

#include <Script.h>
#include <optional>

#include <Source/system/EventListener.h>
#include <Source/system/Microcontroller/MiconMessage.h>

TCLASS()
class SaisenBoxDirector : public Tako::Script
{
    GENERATED_BODY()

public:

    void BeginPlay() override;


private:

    void OnSensorOn(const Event::MiconSensorOnEvent& event);
    void OnSensorOff(const Event::MiconSensorOffEvent& event);

private:
    TPROPERTY(Edit, ClampMin = 1, Tooltip = "この長さ（ms）ごとに 1 枚と数える")
    uint32_t estimateIntervalMs_ = 90;

    TPROPERTY(Edit, ClampMin = 1, Tooltip = "1 回の ON で数える最大の枚数")
    uint32_t estimateMaxCount_ = 3;

    std::optional<EventSubscription> onSubscription_;
    std::optional<EventSubscription> offSubscription_;

};