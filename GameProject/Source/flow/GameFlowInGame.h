#pragma once
#include <Source/flow/GameFlow.h>

class GameFlowInGame : public GameFlow
{
public:
    using GameFlow::GameFlow;

    void Begin() override;
    void Tick(float deltaTime) override {}

private:

};