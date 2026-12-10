#include "TimeLimitView.h"

#include <UILayoutComponent.h>
#include <Actor.h>
#include <utility/GameLog.h>
#include <BehaviorTreeComponent.h>
#include <BehaviorTree.h>


using namespace Tako;

void TimeLimitView::BeginPlay()
{
    /// TimeLimitスクリプトを取得する
    if (pTimeLimit_ = GetTimeLimitScript(); !pTimeLimit_)
    {
        GameLog::Error(*this, "TimeLimit スクリプトが見つかりませんでした。");
    }

    /// TimeLimit スクリプトを Blackboard に設定する
    SetPointersToBlackboard();

    /// UILayoutComponentが設定されているか確認する
    if (!GetOwner()->GetComponent<UILayoutComponent>())
    {
        GameLog::Error(*this, "UILayoutComponent が設定されていません。");
    }

    ssGameStart_ = EventListener::GetInstance()->Subscribe<Event::GameStart>(
        std::bind(&TimeLimitView::OnGameStart, this, std::placeholders::_1)
    );

    ssClaimTimeBonus_ = EventListener::GetInstance()->Subscribe<Event::ClaimTimeBonus>(
        std::bind(&TimeLimitView::OnClaimTimeBonus, this, std::placeholders::_1)
    );
}

void TimeLimitView::Tick(float deltaTime)
{
}

float TimeLimitView::GetRemainingTimeDisplayed() const
{
    if (!pTimeLimit_)
    {
        GameLog::Error(*this, "TimeLimit スクリプトが見つかりませんでした。");
        return 0.0f;
    }

    return pTimeLimit_->GetRemainingTime() + 1.0f;
}

TimeLimit* TimeLimitView::GetTimeLimitScript() const
{
    Actor* timeLimitActor = GetOwner()->Resolve(timeLimitActor_);

    if (!timeLimitActor)
    {
        GameLog::Error(*this, "TimeLimitActor の解決に失敗しました。ActorRefが設定されているか確認してください。");
        return nullptr;
    }

    return timeLimitActor->GetScript<TimeLimit>();
}

Tako::BTBlackboard* TimeLimitView::GetBlackboard()
{
    BehaviorTreeComponent* component = nullptr;
    component = GetOwner()->GetComponent<BehaviorTreeComponent>();
    if (!component)
    {
        GameLog::Error(*this, "BehaviorTreeComponent が設定されていません。");
        return nullptr;
    }

    return component->GetTree().GetBlackboard();
}

void TimeLimitView::SetPointersToBlackboard()
{
    if (!pTimeLimit_) return;

    auto bb = GetBlackboard();
    if (!bb) return;

    // Blackboard に TimeLimitView のポインタを設定する
    bb->SetPtr("TimeLimit", pTimeLimit_);
    bb->SetPtr("TimeLimitView", this);
}

void TimeLimitView::OnGameStart(const Event::GameStart&)
{
    auto bb = GetBlackboard();
    if (!bb) return;

    bb->SetValue<bool>("IsGameStart", true);
}

void TimeLimitView::OnClaimTimeBonus(const Event::ClaimTimeBonus& event)
{
    auto bb = GetBlackboard();
    if (!bb) return;

    bb->SetValue<bool>("IsClaimedTimeBonus", true);
}
