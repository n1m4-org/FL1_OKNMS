#pragma once

#include <BTNode.h>
#include <BTBlackboard.h>
#include <Vector2.h>

TCLASS(DisplayName = "TimeCondition", Category = "Condition")
class BTTimeLimitTimeCondition : public Tako::BTNode
{
    GENERATED_BODY()

public:
    BTTimeLimitTimeCondition() { SetName("TimeCondition"); }
    virtual ~BTTimeLimitTimeCondition() override = default;

    Tako::BTNodeStatus Execute(Tako::BTBlackboard* bb) override;

    TPROPERTY(Edit, ClampMin = 0, Tooltip = "残り時間がこの値より小さい場合、失敗する")
    float min_ = 0.0f;

    TPROPERTY(Edit, ClampMin = 0, Tooltip = "残り時間がこの値より大きい場合、失敗する")
    float max_ = 10.0f;
};
