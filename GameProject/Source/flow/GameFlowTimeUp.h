#pragma once

#include <flow/GameFlow.h>
#include <UILayoutComponent.h>
#include <optional>
#include <Source/system/EventSubscription.h>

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
    void OnMiconOnEvent() const;

    Tako::UILayoutComponent* pLayoutComponent_ = nullptr;
    State state_ = State::AnimFinishIn;

    float timePointFinishIn_ = 0.0f;
    float elapsedTime_ = 0.0f;

    std::optional<EventSubscription> ssMiconOn_ = std::nullopt;
};
