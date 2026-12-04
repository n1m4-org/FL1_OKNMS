#pragma once

#include <BTNode.h>
#include <utility/GameLog.h>
#include <string>

TCLASS(DisplayName = "Output Log", Category = "AAA")
class BTOutputLog : public Tako::BTNode
{
    GENERATED_BODY()

public:
    virtual ~BTOutputLog() override = default;

    virtual inline Tako::BTNodeStatus Execute(Tako::BTBlackboard* bb) override
    {
        GameLog::Info(*this, "{}", message_);
        return Tako::BTNodeStatus::Success;
    }

private:
    TPROPERTY(Edit)
    std::string message_ = "";
};