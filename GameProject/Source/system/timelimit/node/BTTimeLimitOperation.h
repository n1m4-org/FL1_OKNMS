#pragma once

#include <BTNode.h>
#include <ActorRef.h>
#include <system/timelimit/TimeLimit.h>


TCLASS(DisplayName = "TimeLimit Operation", Category = "Action")
class BTTimeLimitOperation : public Tako::BTNode
{
    GENERATED_BODY()

public:
    BTTimeLimitOperation() = default;
    virtual ~BTTimeLimitOperation() = default;

    Tako::BTNodeStatus Execute(Tako::BTBlackboard* bb) override;

private:
    TPROPERTY(Edit, Required, ActorWith = "TimeLimit", Tooltip = "制限時間アクタ")
    Tako::ActorRef timeLimitActor_;

    TPROPERTY(Edit, Tooltip = "制限時間の操作")
    TimeLimit::State operation_ = TimeLimit::State::Ready;
};
