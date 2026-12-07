#include "SaisenBoxDirector.h"

#include <Actor.h>
#include <Source/utility/GameLog.h>

#include <Source/system/Microcontroller/CoinEstimate.h>

#include "LaneInput.h"

void SaisenBoxDirector::BeginPlay()
{
    auto listener = EventListener::GetInstance();
    onSubscription_= listener->Subscribe<Event::MiconSensorOnEvent>([this](const Event::MiconSensorOnEvent& event) { OnSensorOn(event); });
    offSubscription_= listener->Subscribe<Event::MiconSensorOffEvent>([this](const Event::MiconSensorOffEvent& event) { OnSensorOff(event); });
}

void SaisenBoxDirector::EndPlay() {
    onSubscription_.reset();
    offSubscription_.reset();
}

void SaisenBoxDirector::OnSensorOn(const Event::MiconSensorOnEvent& event)
{
    // 赤外線センサーが ON になったときの処理
    infos_[static_cast<size_t>(event.side)].active = true;
    infos_[static_cast<size_t>(event.side)].elapsed = 0.f;
}

void SaisenBoxDirector::OnSensorOff(const Event::MiconSensorOffEvent& event)
{
    const uint32_t coinCount = EstimateCoinCount(event.durationMs, estimateIntervalMs_, estimateMaxCount_);
    // ここで coinCount を使用して、ゲーム内の処理を行う
    GameLog::Info(*this, "Coin off: {} ms -> {} coins", event.durationMs, coinCount);
    
    uint16_t send = infos_[static_cast<size_t>(event.side)].sendCount;
    if (coinCount <= send) return;
    auto actually = coinCount - send;

    auto actor = GetOwner()->Resolve(laneInput_);
    if (!actor) return;
    auto liScript = actor->GetScript<LaneInput>();
    if (!liScript) return;

    liScript->Deliver(static_cast<Lane::Side>(event.side), actually);
}
