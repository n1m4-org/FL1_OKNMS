#include "BTTimeLimitViewWarn.h"
#include <BTBlackboard.h>
#include <UILayoutComponent.h>
#include <UILayout.h>
#include <Actor.h>
#include <utility/GameLog.h>

#include <system/timelimit/TimeLimitView.h>
#include <system/timelimit/TimeLimit.h>

#include <cmath>

using namespace Tako;

BTNodeStatus BTTimeLimitViewWarn::Execute(BTBlackboard* bb)
{
    /// ビューを取得
    auto view = bb->GetPtr<TimeLimitView>("TimeLimitView");
    if (!view)
    {
        GameLog::Error(*this, "TimeLimitView が Blackboard に設定されていません。");
        return Tako::BTNodeStatus::Failure;
    }

    /// TimeLimit を取得
    auto limit = bb->GetPtr<TimeLimit>("TimeLimit");
    if (!limit)
    {
        GameLog::Error(*this, "TimeLimit が Blackboard に設定されていません。");
        return Tako::BTNodeStatus::Failure;
    }


    /// 前回と同じ秒数なら何もしない
    const int kSec = static_cast<int>(std::floor(limit->GetRemainingTime()));
    const int kSecBefore = bb->GetInt("WarnLastSec", -1);

    if (kSecBefore == kSec)
    {
        return BTNodeStatus::Success;
    }

    // Blackboardに保存
    bb->SetInt("WarnLastSec", kSec);

    /// アニメーションを再生する
    auto* ulc = view->GetOwner()->GetComponent<UILayoutComponent>();
    if (!ulc)
    {
        GameLog::Error(*this, "TimeLimitView のオーナーに UILayoutComponent が設定されていません。");
        return Tako::BTNodeStatus::Failure;
    }

    auto& animator = ulc->GetLayout().GetAnimator();
    animator.Play("AnimLittleTimeLeft", "Time");

    return BTNodeStatus::Success;
}
