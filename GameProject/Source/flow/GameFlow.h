#pragma once

#include <flow/GameFlowContext.h>

enum class GameFlowType
{
    Intro,
    MainGame,
    kCount
};


class GameFlow
{
public:
    GameFlow(GameFlowContext& ctx) : ctx_(ctx) {}
    virtual ~GameFlow() = default;

    virtual void Begin() = 0;
    virtual void Tick(float deltaTime) = 0;

    bool IsFlowFinished() const { return isFlowFinished_; }
    GameFlowContext& GetContext() { return ctx_; }

protected:
    // 次のゲームフローに遷移させるフラグを立てます
    void GoNextFlow();

private:
    GameFlowContext& ctx_;
    bool isFlowFinished_ = false;
};


