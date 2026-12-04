#pragma once

#include <BTNode.h>

TCLASS(DisplayName = "TimeLimitView Play Warn", Category = "Action")
class BTTimeLimitViewWarn : public Tako::BTNode
{
    GENERATED_BODY()

public:
    Tako::BTNodeStatus Execute(Tako::BTBlackboard* bb) override;

};
