#pragma once

#include <BTNode.h>

TCLASS(DisplayName = "FlagPulse", Category = "Condition")
class BTFlagPulse : public Tako::BTNode
{
    GENERATED_BODY()

public:
    Tako::BTNodeStatus Execute(Tako::BTBlackboard* bb) override;


private:
    TPROPERTY(Edit, Required)
    std::string flagName_;

    TPROPERTY(Edit, Tooltip = "フラグが true のときに、フラグを false に上書きするかどうか")
    bool enableOverwrite_ = true;
};
