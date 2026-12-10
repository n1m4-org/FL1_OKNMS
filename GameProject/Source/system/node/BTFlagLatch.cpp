#include "BTFlagLatch.h"

#include <BTBlackboard.h>


Tako::BTNodeStatus BTFlagLatch::Execute(Tako::BTBlackboard* bb)
{
    if (flagName_.empty()) return Tako::BTNodeStatus::Failure;

    if (bb->GetAs<bool>(flagName_, false) || latched_)
    {
        latched_ = true;
        return Tako::BTNodeStatus::Success;
    }

    return Tako::BTNodeStatus::Failure;
}
