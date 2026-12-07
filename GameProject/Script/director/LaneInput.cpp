#include "LaneInput.h"

#include <Actor.h>
#include <BaseScene.h>

#include "LaneManager.h"
#include "system/EventListener.h"
#include "system/Microcontroller/MiconMessage.h"
#include "utility/GameLog.h"

#ifdef TAKO_EDITOR
#include "imgui.h"
#endif

void LaneInput::BeginPlay()
{
    subscription_ = EventListener::GetInstance()->Subscribe
    <Event::MiconSensorEvent>([this](const Event::MiconSensorEvent& event)
    {
        Deliver(event.side == MiconIrSide::Left ? Lane::Side::Left : Lane::Side::Right);
    });

    auto actor = GetOwner()->Resolve(laneManager_);
    if(!actor) return;
    pManager_ = actor->GetScript<LaneManager>();
    if (!pManager_) GameLog::Warning(*this, "LaneManager is not found.");
}

void LaneInput::EndPlay()
{
    pManager_ = nullptr;
    subscription_.reset();
}

#ifdef TAKO_EDITOR
bool LaneInput::DrawCustomImGui()
{
    ImGui::SeparatorText("Debug Input");

    // 編集中に押すと、Play していないシーンの皿の量が変わってしまうので、Play 中だけ押せる
    const bool playing = GetOwner()->GetScene()->IsPlaying();

    ImGui::BeginDisabled(!playing || !pManager_);
    if (ImGui::Button("Left +1"))
    {
        Deliver(Lane::Side::Left);
    }
    ImGui::SameLine();
    if (ImGui::Button("Right +1"))
    {
        Deliver(Lane::Side::Right);
    }
    ImGui::EndDisabled();

    if (!playing)
    {
        ImGui::TextDisabled("(Play only)");
    }
    else if (!pManager_)
    {
        ImGui::TextColored({ 0.95f, 0.35f, 0.35f, 1.f }, "LaneManager is not set");
    }

    return false;
}
#endif

void LaneInput::Deliver(Lane::Side side) const
{
    if (!pManager_) return;

    auto lane = pManager_->FindBySide(side);
    if (!lane) return;

    lane->ReceiveInput(amount_);
}
