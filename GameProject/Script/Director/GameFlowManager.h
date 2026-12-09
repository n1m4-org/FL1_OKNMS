#pragma once

#include <Script.h>
#include <flow/GameFlow.h>
#include <memory>

TCLASS()
class GameFlowManager : public Tako::Script
{
    GENERATED_BODY()

public:
    GameFlowManager();


    void BeginPlay() override;


    void Tick(float deltaTime) override;



    void LateTick(float deltaTime) override;

private:
    void ChangeFlow(GameFlowType flowType);
    void MakeFlowContext();

    std::unique_ptr<GameFlow> pCurrentFlow_;

    // 現在のゲームフローの種類
    GameFlowType currentFlowType_ = GameFlowType::Intro;

    // ゲームフローに渡すデータ
    GameFlowContext flowCtx_;
};
