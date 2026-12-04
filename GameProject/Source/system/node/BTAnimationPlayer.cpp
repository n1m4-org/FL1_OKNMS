#include "BTAnimationPlayer.h"

#include <BTActorNodes.h>
#include <Actor.h>
#include <BTBlackboard.h>
#include <utility/GameLog.h>
#include <UILayoutComponent.h>
#include <UILayout.h>

using namespace Tako;

Tako::BTNodeStatus BTAnimationPlayer::Execute(Tako::BTBlackboard* bb)
{
    auto owner = bb->GetPtr<Actor>(kBTOwnerKey);
    auto target = owner->Resolve(targetActor_);
    if (!target)
    {
        GameLog::Error(*this, "アクタが設定されていません。");
        return Tako::BTNodeStatus::Failure;
    }

    auto ulc = target->GetComponent<UILayoutComponent>();

    if (!ulc)
    {
        GameLog::Error(*this, "UILayoutComponent が設定されていません。");
        return Tako::BTNodeStatus::Failure;
    }

    auto& animator = ulc->GetLayout().GetAnimator();
    
    if (operation == AnimationOperation::Play)
    {
        animator.Play(clipName_, target_);
    }
    else if (operation == AnimationOperation::Stop)
    {
        animator.Stop(clipName_, target_);
    }

    return Tako::BTNodeStatus::Success;
}
