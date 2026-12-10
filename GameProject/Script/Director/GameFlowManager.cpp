#include "GameFlowManager.h"
#include <Source/flow/GameFlowIntro.h>
#include <Source/flow/GameFlowInGame.h>
#include <utility/GameLog.h>



GameFlowManager::GameFlowManager()
{

}

void GameFlowManager::BeginPlay()
{
    // フローに必要なデータを作成する
    MakeFlowContext();

    // 初期ステートをIntroに設定
    ChangeFlow(GameFlowType::Intro);
    pCurrentFlow_->Begin();
}

void GameFlowManager::Tick(float deltaTime)
{
    if (!pCurrentFlow_) return;

    pCurrentFlow_->Tick(deltaTime);
}

void GameFlowManager::LateTick(float deltaTime)
{
    if (!pCurrentFlow_) return;

    if (pCurrentFlow_->IsFlowFinished())
    {
        uint32_t nextFlowIndex = (static_cast<uint32_t>(currentFlowType_) + 1) % static_cast<uint32_t>(GameFlowType::kCount);
        auto nextFlowType = static_cast<GameFlowType>(nextFlowIndex);
        ChangeFlow(nextFlowType);
        if (pCurrentFlow_) pCurrentFlow_->Begin();
    }
}

void GameFlowManager::ChangeFlow(GameFlowType next)
{
    pCurrentFlow_.reset();

    switch (next)
    {
    case GameFlowType::Intro:
        pCurrentFlow_ = std::make_unique<GameFlowIntro>(flowCtx_);
        break;

    case GameFlowType::MainGame:
        pCurrentFlow_ = std::make_unique<GameFlowInGame>(flowCtx_);
    }

    // 現在のゲームフローの種類を更新
    currentFlowType_ = next;
}

void GameFlowManager::MakeFlowContext()
{
    flowCtx_.pOwner = GetOwner();
    flowCtx_.pLayoutComponent = GetOwner()->GetComponent<Tako::UILayoutComponent>();

    if (!flowCtx_.pLayoutComponent)
    {
        GameLog::Error(*this, "UILayoutComponentが見つかりません");
    }
}

