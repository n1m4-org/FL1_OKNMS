#pragma once

#include <flow/GameFlow.h>
#include <UILayoutComponent.h>

class GameFlowTimeUp : public GameFlow
{
public:
    using GameFlow::GameFlow;

    enum class State { AnimFinishIn, GoNextScene};

    void Begin() override;
    void Tick(float deltaTime) override;
    void End() override;

private:
    void PlayFinishInAnimation();
    void PlayFinishBgInAnimation();

    Tako::UILayoutComponent* pLayoutComponent_ = nullptr;
    State state_ = State::AnimFinishIn;

    float timePointFinishIn_ = 0.0f;
    float elapsedTime_ = 0.0f;
};
