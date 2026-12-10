#pragma once

#include <flow/GameFlow.h>
#include <UILayoutComponent.h>

class GameFlowIntro : public GameFlow
{
public:
    using GameFlow::GameFlow;

    enum class State { Wait, AnimReady, AnimFight };

    void Begin() override;
    void Tick(float deltaTime) override;
    void End() override;

private:
    void PlayReadyAnimation();
    void PlayFightAnimation();

    constexpr static float kWaitDurationSec_ = 2.0f;
    State state_ = State::Wait;

    Tako::UILayoutComponent* pLayoutComponent_ = nullptr;
    float elapsedTime_ = 0.0f;
};