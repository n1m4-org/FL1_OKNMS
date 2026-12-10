#include "BTFlagPulse.h"

#include <BTBlackboard.h>

Tako::BTNodeStatus BTFlagPulse::Execute(Tako::BTBlackboard* bb)
{
    if (flagName_.empty()) return Tako::BTNodeStatus::Failure;

    if (bb->GetAs<bool>(flagName_, false))
    {
        // フラグが true の場合、フラグを false に上書きする
        if (enableOverwrite_) bb->SetValue<bool>(flagName_, false);

        return Tako::BTNodeStatus::Success;
    }

    return Tako::BTNodeStatus::Failure;
}
