#include "BTUILayout.h"

#include <UILayout.h>

#include <utility/imgui/ImWidgetWrapper.h>
#include <Actor.h>
#include <Component.h>
#include <Source/utility/GameLog.h>
#include <system/timelimit/TimeLimitView.h>
#include <BTBlackboard.h>
#include <BTActorNodes.h>

using namespace Tako;

Tako::BTNodeStatus BTUILayout::Execute(BTBlackboard* bb)
{
    if (!EnsureComponent(bb)) return BTNodeStatus::Failure;
    ApplyLayout();

    return BTNodeStatus::Success;
}

bool BTUILayout::EnsureComponent(BTBlackboard* bb)
{
    auto owner = bb->GetPtr<Actor>(kBTOwnerKey);
    auto pActor = owner->Resolve(targetActor_);

    if (!pActor)
    {
        GameLog::Error(*this, "ターゲットアクタの解決に失敗しました。ActorRefが設定されているか確認してください。");
        return false;
    }

    pComponent_ = pActor->GetComponent<UILayoutComponent>();

    if (!pComponent_)
    {
        GameLog::Error(*this, "UILayoutComponentの取得に失敗しました。設定したアクタが当該コンポーネントを持っているか確認してください。");
        return false;
    }

    return true;
}

void BTUILayout::ApplyLayout()
{
    if (!pComponent_) return;

    auto& layout = pComponent_->GetLayout();

    if (layoutData_.anchorMin || layoutData_.anchorMax)
    {
        layout.SetAnchor(elementName_, 
            layoutData_.anchorMin ? 
            layoutData_.anchorMin.value() : 
            layout.GetAnchorMin(elementName_),
            layoutData_.anchorMax ? 
            layoutData_.anchorMax.value() :
            layout.GetAnchorMax(elementName_)
        );
    }

    if (layoutData_.position)
    {
        layout.SetPosition(elementName_, layoutData_.position.value());
    }

    if (layoutData_.size)
    {
        layout.SetSize(elementName_, layoutData_.size.value());
    }

    if (layoutData_.rotation)
    {
        layout.SetRotation(elementName_, layoutData_.rotation.value());
    }

    if (layoutData_.color)
    {
        layout.SetColor(elementName_, layoutData_.color.value());
    }

    if (layoutData_.uvLeftTop && layoutData_.uvSize)
    {
        layout.SetUV(elementName_, layoutData_.uvLeftTop.value(), layoutData_.uvSize.value());
    }

    if (layoutData_.flipX || layoutData_.flipY)
    {
        layout.SetFlip(elementName_,
            layoutData_.flipX ? layoutData_.flipX.value() : layout.IsFlipX(elementName_),
            layoutData_.flipY ? layoutData_.flipY.value() : layout.IsFlipY(elementName_)
        );
    }

    if (layoutData_.visible)
    {
        layout.SetVisible(elementName_, layoutData_.visible.value());
    }

    layout.Update();
}
