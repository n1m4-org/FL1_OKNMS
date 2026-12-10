#pragma once

#include <flow/GameFlow.h>
#include <UILayoutComponent.h>

class GameFlowTimeUp : public GameFlow
{
public:
    using GameFlow::GameFlow;

    enum class State { AnimFinishIn, AnimFinishOut };

    void Begin() override;
    void Tick(float deltaTime) override;
    void End() override;

private:
    void PlayFinishInAnimation();
    void PlayFinishBgInAnimation();

    Tako::UILayoutComponent* pLayoutComponent_ = nullptr;
    State state_ = State::AnimFinishIn;
};
