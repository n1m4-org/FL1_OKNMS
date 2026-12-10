#include "BTTimeLimitOperation.h"

#include <BTActorNodes.h>
#include <BTBlackboard.h>
#include <Actor.h>
#include <utility/GameLog.h>

using namespace Tako;

Tako::BTNodeStatus BTTimeLimitOperation::Execute(Tako::BTBlackboard* bb)
{
    auto owner = bb->GetPtr<Actor>(kBTOwnerKey);
    auto actor = owner->Resolve(timeLimitActor_);
    if (!actor)
    {
        GameLog::Error(*this, "制限時間アクタが設定されていません。");
        return Tako::BTNodeStatus::Failure;
    }

    auto limit = actor->GetScript<TimeLimit>();
    if (!limit)
    {
        GameLog::Error(*this, "制限時間アクタに TimeLimit スクリプトが設定されていません。");
        return Tako::BTNodeStatus::Failure;
    }

    /// 制限時間の操作を実行する
    if (operation_ == TimeLimit::State::Ready)
    {
        limit->Reset();
    }
    else if (operation_ == TimeLimit::State::Running)
    {
        limit->Start();
    }
    else if (operation_ == TimeLimit::State::Paused)
    {
        limit->Pause();
    }

    return BTNodeStatus::Success;
}
