#pragma once

#include <BTNode.h>
#include <ActorRef.h>
#include <UILayoutComponent.h>
#include <string>
#include <Vector2.h>
#include <ColorFunc.h>
#include <optional>
#include <Actor.h>

TSTRUCT()
struct UILayoutData
{
    GENERATED_STRUCT_BODY()

    TPROPERTY(Edit, Tooltip = "親矩形内の基準 (0..1)。Min と Max が異なる軸は親に合わせて伸縮する")
    std::optional<Tako::Vector2>   anchorMin    = std::nullopt;       ///< 親矩形内の基準 (0..1)。Min と Max が異なる軸は親に合わせて伸縮する

    TPROPERTY(Edit, Tooltip = "親矩形内の基準 (0..1)。Min と Max が異なる軸は親に合わせて伸縮する")
    std::optional<Tako::Vector2>   anchorMax    = std::nullopt;

    TPROPERTY(Edit, Tooltip = "自身の基準点 (0..1)。回転の中心も兼ねる")
    std::optional<Tako::Vector2>   pivot        = std::nullopt;       ///< 自身の基準点 (0..1)。回転の中心も兼ねる

    TPROPERTY(Edit, Tooltip = "アンカー基準点から pivot までのずれ（基準解像度 px）")
    std::optional<Tako::Vector2>   position     = std::nullopt;       ///< アンカー基準点から pivot までのずれ（基準解像度 px）

    TPROPERTY(Edit, Tooltip = "伸縮しない軸はサイズ、伸縮する軸はアンカー幅との差分（基準解像度 px）")
    std::optional<Tako::Vector2>   size         = std::nullopt;       ///< 伸縮しない軸はサイズ、伸縮する軸はアンカー幅との差分（基準解像度 px）

    TPROPERTY(Edit, Tooltip = "回転角度（度数法）")
    std::optional<float>           rotation     = std::nullopt;     ///< 度数法。子には継承しない

    TPROPERTY(Edit, Tooltip = "描画色。子には継承しない")
    std::optional<Tako::Color>     color        = std::nullopt;

    TPROPERTY(Edit, Tooltip = "テクスチャ上の切り出し位置（px）")
    std::optional<Tako::Vector2>   uvLeftTop    = std::nullopt;       ///< テクスチャ上の切り出し位置（px）

    TPROPERTY(Edit, Tooltip = "テクスチャ上の切り出しサイズ（px）")
    std::optional<Tako::Vector2>   uvSize       = std::nullopt;       ///< テクスチャ上の切り出しサイズ（px）
    
    TPROPERTY(Edit, Tooltip = "テクスチャ上の切り出し位置（px）")
    std::optional<bool>            flipX        = std::nullopt;

    TPROPERTY(Edit, Tooltip = "テクスチャ上の切り出し位置（px）")
    std::optional<bool>            flipY        = std::nullopt;

    TPROPERTY(Edit, Tooltip = "false なら子も描画しない")
    std::optional<bool>            visible      = std::nullopt;     ///< false なら子も描画しない
};

TCLASS(DisplayName = "Change UI Layout Property", Category = "Action")
class BTUILayout : public Tako::BTNode
{
    GENERATED_BODY()

public:
    Tako::BTNodeStatus Execute(Tako::BTBlackboard* bb) override;

private:
    bool EnsureComponent(Tako::BTBlackboard* bb);
    void ApplyLayout();

    TPROPERTY(Edit, Required, ActorWith = "UILayoutComponent", Tooltip = "UILayoutComponentを持つアクター")
    Tako::ActorRef targetActor_;

    TPROPERTY(Edit, Required, Tooltip = "UILayoutComponentの子の要素名")
    std::string elementName_;

    TPROPERTY(Edit, Tooltip = "変更するレイアウト情報")
    UILayoutData layoutData_;

    Tako::UILayoutComponent* pComponent_ = nullptr;
};