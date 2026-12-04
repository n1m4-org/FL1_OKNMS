#pragma once

#include <BTNode.h>
#include <ActorRef.h>

TENUM()
enum class AnimationOperation { Play, Stop };

TCLASS(DisplayName = "Animation Player", Category = "Action")
class BTAnimationPlayer : public Tako::BTNode
{
    GENERATED_BODY()

public:
    virtual ~BTAnimationPlayer() override = default;

    Tako::BTNodeStatus Execute(Tako::BTBlackboard* bb) override;

private:
    TPROPERTY(Edit)
    AnimationOperation operation;

    TPROPERTY(Edit, Required)
    Tako::ActorRef targetActor_;

    TPROPERTY(Edit, Required)
    std::string clipName_;

    TPROPERTY(Edit, Required)
    std::string target_;
};
