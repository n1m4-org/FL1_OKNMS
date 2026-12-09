#include "GameFlowIntro.h"
#include <UILayoutComponent.h>
#include <UILayout.h>

using namespace Tako;

void GameFlowIntro::Begin()
{
    state_ = State::Wait;
}

void GameFlowIntro::Tick(float deltaTime)
{
    if (state_ == State::Wait)
    {
        if (elapsedTime_ >= kWaitDurationSec_)
        {
            PlayReadyAnimation();
            state_ = State::AnimReady;
        }
    }
    else if (state_ == State::AnimReady)
    {
        // Readyアニメーションが終了したかどうかの判定を行う
        auto ulc = GetContext().pLayoutComponent;
        if (!ulc)
        {
            return;
        }

        bool isPlaying = ulc->GetLayout().GetAnimator().IsPlaying("AnimIntroReady", "ready");
        if (!isPlaying)
        {
            PlayFightAnimation();
            state_ = State::AnimFight;
        }
    }
    else if (state_ == State::AnimFight)
    {
        // Fightアニメーションが終了したかどうかの判定を行う
        auto ulc = GetContext().pLayoutComponent;
        if (!ulc)
        {
            return;
        }

        bool isPlaying = ulc->GetLayout().GetAnimator().IsPlaying("AnimIntroFight", "fight");
        if (!isPlaying)
        {
            // ゲーム開始イベントを発行
            this->GoNextFlow();
        }
    }

    // 経過時間を更新
    elapsedTime_ += deltaTime;
}

void GameFlowIntro::PlayReadyAnimation()
{
    auto ulc = GetContext().pLayoutComponent;
    if (!ulc)
    {
        return;
    }

    // Readyアニメーションを再生するために、"ready"レイヤーを表示する
    ulc->GetLayout().SetVisible("ready", true);

    ulc->GetLayout().GetAnimator().Play("AnimIntroReady", "ready");
}

void GameFlowIntro::PlayFightAnimation()
{
    auto ulc = GetContext().pLayoutComponent;
    if (!ulc)
    {
        return;
    }

    // Fightアニメーションを再生するために、"fight"レイヤーを表示する
    ulc->GetLayout().SetVisible("fight", true);

    ulc->GetLayout().GetAnimator().Play("AnimIntroFight", "fight");
}
