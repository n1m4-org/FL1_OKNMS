#include "GameFlowManager.h"
#include <Source/flow/GameFlowIntro.h>
#include <Source/flow/GameFlowInGame.h>
#include <Source/flow/GameFlowTimeUp.h>
#include <utility/GameLog.h>
#include <UILayout.h>


using namespace Tako;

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
    // (存在すれば) 現在のフローの終了処理を行う
    if (pCurrentFlow_)
    {
        pCurrentFlow_->End();
    }

    // 現在のフローを破棄する
    pCurrentFlow_.reset();

    // 次のフローを生成する
    switch (next)
    {
    case GameFlowType::Intro:
        pCurrentFlow_ = std::make_unique<GameFlowIntro>(flowCtx_);
        break;

    case GameFlowType::MainGame:
        pCurrentFlow_ = std::make_unique<GameFlowInGame>(flowCtx_);
        break;

    case GameFlowType::TimeUp:
        pCurrentFlow_ = std::make_unique<GameFlowTimeUp>(flowCtx_);
        break;
    }

    // 現在のゲームフローの種類を更新
    currentFlowType_ = next;
}

void GameFlowManager::MakeFlowContext()
{
    flowCtx_.pOwner = GetOwner();
    flowCtx_.pLayouts.clear();
    
    for (const auto& component : GetOwner()->GetComponents())
    {
        assert(component);

        // UILayoutComponentじゃないコンポーネントはスキップする
        if (!component->IsA<UILayoutComponent>())
        {
            continue;
        }

        auto ulc = static_cast<UILayoutComponent*>(component.get());
        const std::string& name = ulc->GetLayout().GetName();

        if (name.empty())
        {
            GameLog::Error(*this, "名前が指定されていないUILayoutComponentがあります。");
            continue;
        }

        // 同じ名前のUILayoutComponentがすでに存在する場合はエラーを出力する
        // https://cpprefjp.github.io/reference/unordered_map/unordered_map/emplace.html
        if (!flowCtx_.pLayouts.emplace(name, ulc).second)
        {
            GameLog::Error(*this, "同じ名前のUILayoutComponentが複数存在します。name: {}", name);
        }
    }
}

