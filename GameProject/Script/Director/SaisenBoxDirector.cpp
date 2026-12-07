#include "SaisenBoxDirector.h"

#include <Source/utility/GameLog.h>

#include <Source/system/Microcontroller/CoinEstimate.h>

void SaisenBoxDirector::BeginPlay()
{
    auto listener = EventListener::GetInstance();
    onSubscription_= listener->Subscribe<Event::MiconSensorOnEvent>([this](const Event::MiconSensorOnEvent& event) { OnSensorOn(event); });
    offSubscription_= listener->Subscribe<Event::MiconSensorOffEvent>([this](const Event::MiconSensorOffEvent& event) { OnSensorOff(event); });
}

void SaisenBoxDirector::OnSensorOn(const Event::MiconSensorOnEvent& event)
{
    // 赤外線センサーが ON になったときの処理
}

void SaisenBoxDirector::OnSensorOff(const Event::MiconSensorOffEvent& event)
{
    const uint32_t coinCount = EstimateCoinCount(event.durationMs, estimateIntervalMs_, estimateMaxCount_);
    // ここで coinCount を使用して、ゲーム内の処理を行う
    GameLog::Info(*this, "Coin off: {} ms -> {} coins", event.durationMs, coinCount);
}
