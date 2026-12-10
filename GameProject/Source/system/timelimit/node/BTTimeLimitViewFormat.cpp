#include "BTTimeLimitViewFormat.h"
#include <system/timelimit/TimeLimitView.h>
#include <BTBlackboard.h>
#include <UILayoutComponent.h>
#include <UILayout.h>
#include <Source/utility/GameLog.h>
#include <Source/utility/Sound.h>
#include <Actor.h>

using namespace Tako;

Tako::BTNodeStatus BTTimeLimitViewTextUpdateNormal::Execute(Tako::BTBlackboard* bb)
{
    /// ビューを取得
    auto pTimeLimitView = bb->GetPtr<TimeLimitView>("TimeLimitView");
    if (!pTimeLimitView)
    {
        GameLog::Error(*this, "TimeLimitView が Blackboard に設定されていません。");
        return BTNodeStatus::Failure;
    }

    /// UILayoutComponent を取得
    auto owner = pTimeLimitView->GetOwner();
    UILayoutComponent* ulc = owner->GetComponent<UILayoutComponent>();

    const float kDisplayTime = pTimeLimitView->GetRemainingTimeDisplayed();

    /// 残り時間を分と秒に変換して表示する
    float min = kDisplayTime / 60.0f;
    min = std::floor(min);
    float sec = kDisplayTime - static_cast<int>(min) * 60.0f;
    sec = std::floor(sec);

    /// UI に残り時間を反映する (秒は 0埋め 2桁表示にする)
    ulc->GetLayout().SetText("Time", std::format("{}:{:02}", min, sec));

    if (!isAnimationStopped_)
    {
        ulc->GetLayout().GetAnimator().Stop("AnimLittleTimeLeft", "Time");
        isAnimationStopped_ = true;
    }

    return BTNodeStatus::Success;
}

Tako::BTNodeStatus BTTimeLimitViewTextUpdateWarn::Execute(Tako::BTBlackboard* bb)
{
    /// ビューを取得
    auto pTimeLimitView = bb->GetPtr<TimeLimitView>("TimeLimitView");
    if (!pTimeLimitView)
    {
        GameLog::Error(*this, "TimeLimitView が Blackboard に設定されていません。");
        return BTNodeStatus::Failure;
    }

    /// UILayoutComponent を取得
    auto owner = pTimeLimitView->GetOwner();
    UILayoutComponent* ulc = owner->GetComponent<UILayoutComponent>();

    const float kDisplayTime = pTimeLimitView->GetRemainingTimeDisplayed();

    /// 残り時間を分と秒に変換して表示する
    float min = kDisplayTime / 60.0f;
    min = std::floor(min);
    float sec = kDisplayTime - static_cast<int>(min) * 60.0f;
    sec = std::floor(sec);

	const int kCurrentSec = static_cast<int>(sec);

	/// 秒数が変わった時に一回だけ警告音を鳴らす
	if (kCurrentSec != prevSec_)
	{
		Sound::PlayOneShot(owner, "SE_TimeWarning");
		prevSec_ = kCurrentSec;
	}

	/// UI に残り時間を反映する (秒は 0埋め 2桁表示にする)
	ulc->GetLayout().SetText("Time", std::format("{}", sec));

    return BTNodeStatus::Success;
}
