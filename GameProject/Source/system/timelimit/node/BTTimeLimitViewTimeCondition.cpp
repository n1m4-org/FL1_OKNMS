#include "BTTimeLimitViewTimeCondition.h"

#include <system/timelimit/TimeLimitView.h>
#include <BTBlackboard.h>



Tako::BTNodeStatus BTTimeLimitViewTimeCondition::Execute(Tako::BTBlackboard* bb)
{
    auto pTimeLimit = bb->GetPtr<TimeLimitView>("TimeLimitView");
    if (!pTimeLimit)
    {
        return Tako::BTNodeStatus::Failure;
    }

    float remaining = pTimeLimit->GetRemainingTimeDisplayed();

    /// min と max の整合性を確認し修正する
    if (min_ > max_)
    {
        max_ = std::max(max_, min_);
        min_ = std::min(min_, max_);
    }

    /// 残り時間が min 以下、または max より大きい場合は失敗とする
    if (remaining <= min_ || remaining > max_)
    {
        return Tako::BTNodeStatus::Failure;
    }

    return Tako::BTNodeStatus::Success;
}

