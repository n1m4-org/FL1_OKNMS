#include "SaisenBoxDirector.h"

#include <Actor.h>
#include <Source/utility/GameLog.h>

#include <Source/system/Microcontroller/CoinEstimate.h>

#include "LaneInput.h"

namespace
{
    Lane::Side ToLaneSide(MiconIrSide side)
    {
        switch (side)
        {
        case MiconIrSide::Left:  return Lane::Side::Left;
        case MiconIrSide::Right: return Lane::Side::Right;
        }
        return Lane::Side::Left;
    }
}

void SaisenBoxDirector::BeginPlay()
{
    auto listener = EventListener::GetInstance();
    onSubscription_= listener->Subscribe<Event::MiconSensorOnEvent>([this](const Event::MiconSensorOnEvent& event) { OnSensorOn(event); });
    offSubscription_= listener->Subscribe<Event::MiconSensorOffEvent>([this](const Event::MiconSensorOffEvent& event) { OnSensorOff(event); });

    auto actor = GetOwner()->Resolve(laneInput_);
    if (!actor) return;
    pLaneInput_ = actor->GetScript<LaneInput>();
    if (!pLaneInput_) GameLog::Warning(*this, "LaneInput is not found.");
}

void SaisenBoxDirector::EndPlay()
{
    onSubscription_.reset();
    offSubscription_.reset();
    pLaneInput_ = nullptr;
    infos_ = {};
}

void SaisenBoxDirector::Tick(float deltaTime)
{
    Update(MiconIrSide::Left, infos_[static_cast<size_t>(MiconIrSide::Left)], deltaTime);
    Update(MiconIrSide::Right, infos_[static_cast<size_t>(MiconIrSide::Right)], deltaTime);
}

void SaisenBoxDirector::OnSensorOn(const Event::MiconSensorOnEvent& event)
{
    // 赤外線センサーが ON になったときの処理
    auto& info = infos_[static_cast<size_t>(event.side)];
    info.active = true;
    info.elapsed = 0.f;
    info.sendCount = 0;
}

void SaisenBoxDirector::OnSensorOff(const Event::MiconSensorOffEvent& event)
{
    auto& info = infos_[static_cast<size_t>(event.side)];
    info.active = false;

    const uint32_t coinCount = EstimateCoinCount(event.durationMs, estimateIntervalMs_, estimateMaxCount_);
    GameLog::Info(*this, "Coin off: {} ms -> {} coins", event.durationMs, coinCount);

    // ON 中に推定分を送り切っていれば、OFF で足す分はない
    if (coinCount <= info.sendCount) return;

    const uint32_t shortage = coinCount - info.sendCount;
    info.sendCount = coinCount;
    Send(event.side, shortage);
}

void SaisenBoxDirector::Update(MiconIrSide side, LaneInfo& info, float deltaTime)
{
    if (!info.active) return;

    info.elapsed += deltaTime;

    // sec to ms
    const float ms = info.elapsed * 1000.f;

    // ON になってからの合計の推定。送った分との差だけを送る
    const uint32_t coin = EstimateCoinCount(static_cast<uint32_t>(ms), estimateIntervalMs_, estimateMaxCount_);
    if (coin <= info.sendCount) return;

    const uint32_t diff = coin - info.sendCount;
    info.sendCount = coin;
    Send(side, diff);
}

void SaisenBoxDirector::Send(MiconIrSide side, uint32_t amount) const
{
    if (!pLaneInput_) return;

    // 1 枚ずつ届けることで、とりつかれているレーンでも 1 枚 = 1 ダメージにそろえる
    const Lane::Side laneSide = ToLaneSide(side);
    for (uint32_t i = 0; i < amount; ++i)
    {
        pLaneInput_->Deliver(laneSide, 1);
    }
}
