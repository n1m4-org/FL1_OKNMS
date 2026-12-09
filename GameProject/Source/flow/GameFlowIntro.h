#pragma once

#include <flow/GameFlow.h>
#include <cstdint>


class GameFlowIntro : public GameFlow
{
public:
    using GameFlow::GameFlow;

    enum class State { Wait, AnimReady, AnimFight };

    void Begin() override;
    void Tick(float deltaTime) override;

private:
    void PlayReadyAnimation();
    void PlayFightAnimation();

    constexpr static float kWaitDurationSec_ = 2.0f;
    State state_ = State::Wait;

    float elapsedTime_ = 0.0f;
};