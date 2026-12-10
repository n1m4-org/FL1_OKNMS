#pragma once

#include <BTNode.h>

TCLASS(DisplayName = "FlagLatch", Category = "Condition")
class BTFlagLatch : public Tako::BTNode
{
    GENERATED_BODY()

public:
    Tako::BTNodeStatus Execute(Tako::BTBlackboard* bb) override;

private:
    TPROPERTY(Edit, Required)
    std::string flagName_;
    bool latched_ = false;
};
