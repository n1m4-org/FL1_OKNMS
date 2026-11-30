#include "BTUILayout.h"

#include <UILayout.h>

using namespace Tako;

Tako::BTNodeStatus BTUILayout::Execute(BTBlackboard* bb)
{
    // レイアウトを適用する
    ApplyLayout();

    return BTNodeStatus::Success;
}

#ifdef TAKO_EDITOR
bool BTUILayout::DrawCustomImGui()
{
    //ImGui::
    return false;
}
#endif // TAKO_EDITOR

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
