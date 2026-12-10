#pragma once

#include <BTNode.h>

TCLASS(DisplayName = "TimeLimitView Normal Format", Category = "Action")
class BTTimeLimitViewTextUpdateNormal : public Tako::BTNode
{
    GENERATED_BODY()

public:
    Tako::BTNodeStatus Execute(Tako::BTBlackboard* bb) override;

private:
    bool isAnimationStopped_ = false;
};

TCLASS(DisplayName = "TimeLimitView Warn Format", Category = "Action")
class BTTimeLimitViewTextUpdateWarn : public Tako::BTNode
{
    GENERATED_BODY()

public:
    Tako::BTNodeStatus Execute(Tako::BTBlackboard* bb) override;

private:
	int prevSec_ = -1;
};
