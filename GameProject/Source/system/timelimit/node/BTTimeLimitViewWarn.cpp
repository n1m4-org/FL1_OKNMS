#include "BTTimeLimitViewWarn.h"
#include <BTBlackboard.h>
#include <system/timelimit/TimeLimitView.h>
#include <UILayoutComponent.h>

#include <Actor.h>
#include <UILayout.h>
#include <utility/GameLog.h>

using namespace Tako;

BTNodeStatus BTTimeLimitViewWarn::Execute(BTBlackboard* bb)
{
    auto pTimeLimitView = bb->GetPtr<TimeLimitView>("TimeLimitView");
    if (!pTimeLimitView)
    {
        GameLog::Error(*this, "TimeLimitView が Blackboard に設定されていません。");
        return Tako::BTNodeStatus::Failure;
    }

    auto* pUIComponent = pTimeLimitView->GetOwner()->GetComponent<UILayoutComponent>();
    if (!pUIComponent)
    {
        GameLog::Error(*this, "TimeLimitView のオーナーに UILayoutComponent が設定されていません。");
        return Tako::BTNodeStatus::Failure;
    }

    pUIComponent->GetLayout().GetAnimator().Play("AnimLittleTimeLeft", "Time");

    return BTNodeStatus::Success;
}
