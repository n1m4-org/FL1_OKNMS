#pragma once

#include <Actor.h>
#include <UILayoutComponent.h>

/// <summary>
/// ゲームフローが使用するデータをまとめた構造体
/// </summary>
struct GameFlowContext
{
    Tako::Actor* pOwner = nullptr;
    Tako::UILayoutComponent* pLayoutComponent = nullptr;
};
