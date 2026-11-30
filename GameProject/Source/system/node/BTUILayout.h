#pragma once

#include <BTNode.h>
#include <ActorRef.h>
#include <UILayoutComponent.h>
#include <string>
#include <Vector2.h>
#include <ColorFunc.h>
#include <optional>


struct UILayoutData
{
    std::optional<Tako::Vector2>   anchorMin    = {};       ///< 親矩形内の基準 (0..1)。Min と Max が異なる軸は親に合わせて伸縮する
    std::optional<Tako::Vector2>   anchorMax    = {};
    std::optional<Tako::Vector2>   pivot        = {};       ///< 自身の基準点 (0..1)。回転の中心も兼ねる
    std::optional<Tako::Vector2>   position     = {};       ///< アンカー基準点から pivot までのずれ（基準解像度 px）
    std::optional<Tako::Vector2>   size         = {};       ///< 伸縮しない軸はサイズ、伸縮する軸はアンカー幅との差分（基準解像度 px）
    std::optional<float>           rotation     = 0.0f;     ///< 度数法。子には継承しない
    std::optional<Tako::Color>     color        = {};
    std::optional<Tako::Vector2>   uvLeftTop    = {};       ///< テクスチャ上の切り出し位置（px）
    std::optional<Tako::Vector2>   uvSize       = {};       ///< テクスチャ上の切り出しサイズ（px）
    std::optional<bool>            flipX        = false;
    std::optional<bool>            flipY        = false;
    std::optional<bool>            visible      = true;     ///< false なら子も描画しない
};

TCLASS(DisplayName = "Change UI Layout Property", Category = "Action")
class BTUILayout : public Tako::BTNode
{
    GENERATED_BODY()

public:
    Tako::BTNodeStatus Execute(Tako::BTBlackboard* bb) override;


    #ifdef TAKO_EDITOR
    bool DrawCustomImGui() override;
    #endif // TAKO_EDITOR

private:
    void ApplyLayout();

    TPROPERTY(Edit, Required, ActorWith = "UILayoutComponent", Tooltip = "UILayoutComponentを持つアクター")
    Tako::ActorRef targetActor_;

    TPROPERTY(Edit, Required, Tooltip = "UILayoutComponentの子の要素名")
    std::string elementName_;

    UILayoutData layoutData_;

    Tako::UILayoutComponent* pComponent_ = nullptr;
};