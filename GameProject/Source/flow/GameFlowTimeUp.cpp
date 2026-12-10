#include "GameFlowTimeUp.h"

#include <UILayout.h>
#include <utility/Sound.h>

namespace
{
    const std::string kLayoutName = "UIFinish";
    const std::string kFinishTextName = "finish";
    const std::string kFinishBackgroundName = "background";
    const std::string kAnimationFinishIn = "AnimFinishIn";
    const std::string kAnimationFinishBgIn = "AnimFinishBGIn";
    const std::string kAnimationFinishOut = "AnimFinishOut";
}

void GameFlowTimeUp::Begin()
{
    pLayoutComponent_ = GetContext().FindLayoutComponent(kLayoutName);
    PlayFinishInAnimation();
    PlayFinishBgInAnimation();
    state_ = State::AnimFinishIn;

    Sound::Stop(GetContext().pOwner, "BGM_Game");
    Sound::Play(GetContext().pOwner, "SE_TimeUp");
}

void GameFlowTimeUp::Tick(float deltaTime)
{
    if (state_ == State::AnimFinishIn)
    {
        if (!pLayoutComponent_) return;
        bool isPlaying = pLayoutComponent_->GetLayout().GetAnimator().IsPlaying(kAnimationFinishIn, kFinishTextName);
        if (!isPlaying)
        {
            state_ = State::AnimFinishOut;
        }
    }
}

void GameFlowTimeUp::End()
{
    if (!pLayoutComponent_) return;

    auto& layout = pLayoutComponent_->GetLayout();
    layout.GetAnimator().Play(kAnimationFinishOut, kFinishTextName);
    layout.GetAnimator().Play(kAnimationFinishOut, kFinishBackgroundName);
    layout.SetVisible(kFinishTextName, false);
    layout.SetVisible(kFinishBackgroundName, false);
}

void GameFlowTimeUp::PlayFinishInAnimation()
{
    if (!pLayoutComponent_) return;

    auto& layout = pLayoutComponent_->GetLayout();
    layout.SetVisible(kFinishTextName, true);
    layout.GetAnimator().Play(kAnimationFinishIn, kFinishTextName);
}

void GameFlowTimeUp::PlayFinishBgInAnimation()
{
    if (!pLayoutComponent_) return;

    auto& layout = pLayoutComponent_->GetLayout();
    layout.SetVisible(kFinishBackgroundName, true);
    layout.GetAnimator().Play(kAnimationFinishBgIn, kFinishBackgroundName);
}
