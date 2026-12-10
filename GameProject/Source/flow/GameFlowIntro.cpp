#include "GameFlowIntro.h"
#include <UILayoutComponent.h>
#include <UILayout.h>
#include <utility/Sound.h>

namespace
{
    constexpr std::string_view kLayoutName = "UIIntro";
}

using namespace Tako;

void GameFlowIntro::Begin()
{
    state_ = State::Wait;
    pLayoutComponent_ = GetContext().FindLayoutComponent(kLayoutName);

    // ponytail: BGM は最初の Play で丸ごと展開され、その間（Develop で約 0.3 秒）画面が止まる。Audio Source に先読みが無いので、
    // ここで鳴らしてすぐ止め、止まる位置をゲーム開始の瞬間からシーンの頭へ寄せる。エンジンに先読みが入ったら消す
    Sound::Play(GetContext().pOwner, "BGM_Game");
    Sound::Stop(GetContext().pOwner, "BGM_Game");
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
        if (!pLayoutComponent_)
        {
            return;
        }

        // Readyアニメーションが終了したかどうかの判定を行う
        bool isPlaying = pLayoutComponent_->GetLayout().GetAnimator().IsPlaying("AnimIntroReady", "ready");
        if (!isPlaying)
        {
            PlayFightAnimation();
            state_ = State::AnimFight;
        }
    }


    else if (state_ == State::AnimFight)
    {
        if (!pLayoutComponent_)
        {
            return;
        }

        // Fightアニメーションが終了したかどうかの判定を行う
        bool isPlaying = pLayoutComponent_->GetLayout().GetAnimator().IsPlaying("AnimIntroFight", "fight");
        if (!isPlaying)
        {
            // 次のフローに遷移
            this->GoNextFlow();
        }
    }


    // 経過時間を更新
    elapsedTime_ += deltaTime;
}

void GameFlowIntro::End()
{
    if (!pLayoutComponent_) return;


    /// アニメーションを停止し、レイヤーを非表示にする
    auto& layout = pLayoutComponent_->GetLayout();

    // 停止
    layout.GetAnimator().Stop("AnimIntroReady", "ready");
    layout.GetAnimator().Stop("AnimIntroFight", "fight");

    // 非表示
    layout.SetVisible("ready", false);
    layout.SetVisible("fight", false);
}

void GameFlowIntro::PlayReadyAnimation()
{
    if (!pLayoutComponent_)
    {
        return;
    }

    /// レイヤーを表示し、アニメーションを再生する
    pLayoutComponent_->GetLayout().SetVisible("ready", true);
    pLayoutComponent_->GetLayout().GetAnimator().Play("AnimIntroReady", "ready");
    Sound::Play(GetContext().pOwner, "SE_CountDown");
}

void GameFlowIntro::PlayFightAnimation()
{
    if (!pLayoutComponent_)
    {
        return;
    }

    /// レイヤーを表示し、アニメーションを再生する
    pLayoutComponent_->GetLayout().SetVisible("fight", true);
    pLayoutComponent_->GetLayout().GetAnimator().Play("AnimIntroFight", "fight");
    Sound::Play(GetContext().pOwner, "SE_GameStart");
}
