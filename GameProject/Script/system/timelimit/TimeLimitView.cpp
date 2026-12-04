#include "TimeLimitView.h"

#include <UILayoutComponent.h>
#include <Actor.h>
#include <UILayout.h>
#include <utility/GameLog.h>
#include <BehaviorTreeComponent.h>
#include <BehaviorTree.h>
#include <cmath>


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

    return pTimeLimit_->GetRemainingTime() - 1.0f;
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

void TimeLimitView::SetPointersToBlackboard()
{
    if (!pTimeLimit_) return;

    BehaviorTreeComponent* component = nullptr;
    component = GetOwner()->GetComponent<BehaviorTreeComponent>();
    if (!component)
    {
        GameLog::Error(*this, "BehaviorTreeComponent が設定されていません。");
        return;
    }

    // Blackboard に TimeLimitView のポインタを設定する
    auto bb = component->GetTree().GetBlackboard();
    bb->SetPtr("TimeLimit", pTimeLimit_);
    bb->SetPtr("TimeLimitView", this);
}
