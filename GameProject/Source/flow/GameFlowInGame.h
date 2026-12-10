#pragma once
#include <Source/flow/GameFlow.h>
#include <optional>
#include <system/EventSubscription.h>

class GameFlowInGame : public GameFlow
{
public:
    using GameFlow::GameFlow;

    void Begin() override;
    void Tick(float deltaTime) override {}

private:
    std::optional<EventSubscription> ssTimeUp_ = std::nullopt;
};