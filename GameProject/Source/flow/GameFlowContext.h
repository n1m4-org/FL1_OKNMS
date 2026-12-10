#pragma once

#include <Actor.h>
#include <UILayoutComponent.h>
#include <unordered_map>
#include <string>
#include <Logger.h>

/// <summary>
/// ゲームフローが使用するデータをまとめた構造体
/// </summary>
struct GameFlowContext
{
    Tako::Actor* pOwner = nullptr;
    std::unordered_map<std::string, Tako::UILayoutComponent*> pLayouts;

    Tako::UILayoutComponent* FindLayoutComponent(std::string_view name) const
    {
        auto it = pLayouts.find(std::string(name));
        // 見つからなかった場合は nullptr を返す
        if (it == pLayouts.end())
        {
            Tako::Logger::Log("FindLayoutComponent() : 名前\"%s\"のコンポーネントは見つかりませんでした。", name);
            return nullptr;
        }

        return it->second;
    }
};
