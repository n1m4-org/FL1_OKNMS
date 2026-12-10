#pragma once

#include <Script.h>
#include <ActorRef.h>

#include <system/timelimit/TimeLimit.h>
#include <optional>
#include <system/EventSubscription.h>
#include <Source/event/GameFlowEvent.h>
#include <BTBlackboard.h>
#include <event/TimeLimitEvent.h>

/// <summary>
/// 制限時間UIのビュー
/// TimeLimit スクリプトの残り時間を UI に反映する
/// 肝心のテキスト更新はビヘイビアツリー(BTTimeLimitViewNormal / BTTimeLimitViewWarnなど) で行う
/// </summary>

TCLASS()
class TimeLimitView : public Tako::Script
{
    GENERATED_BODY()

public:
    void BeginPlay() override;
    void Tick(float deltaTime) override;

    float GetRemainingTimeDisplayed() const;

private:
    TimeLimit* GetTimeLimitScript() const;
    Tako::BTBlackboard* GetBlackboard();

    void SetPointersToBlackboard();
    void OnGameStart(const Event::GameStart& event);
    void OnClaimTimeBonus(const Event::ClaimTimeBonus& event);

    TimeLimit* pTimeLimit_ = nullptr;

    TPROPERTY(Edit, Required, ActorWith = "TimeLimit", Tooltip = "TimeLimit コンポーネントを持つアクター")
    Tako::ActorRef timeLimitActor_;

    std::optional<EventSubscription> ssGameStart_ = std::nullopt;
    std::optional<EventSubscription> ssClaimTimeBonus_ = std::nullopt;
};
