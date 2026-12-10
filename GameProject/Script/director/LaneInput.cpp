#include "LaneInput.h"

#include <Actor.h>
#include <BaseScene.h>

#include <event/GameFlowEvent.h>
#include <event/TimeLimitEvent.h>

#include "LaneManager.h"
#include "utility/GameLog.h"
#include "utility/Sound.h"

#ifdef TAKO_EDITOR
#include "imgui.h"
#endif

void LaneInput::BeginPlay()
{
    auto actor = GetOwner()->Resolve(laneManager_);
    if(!actor) return;
    pManager_ = actor->GetScript<LaneManager>();
    if (!pManager_) GameLog::Warning(*this, "LaneManager is not found.");

    // 開始演出が終わるまでは受け付けず、タイムアップしたら止める
    accepting_ = false;
    auto* listener = EventListener::GetInstance();
    ssGameStart_ = listener->Subscribe<Event::GameStart>([this](const Event::GameStart&) { accepting_ = true; });
    ssTimeUp_    = listener->Subscribe<Event::TimeUp>([this](const Event::TimeUp&) { accepting_ = false; });
}

void LaneInput::EndPlay()
{
    ssGameStart_.reset();
    ssTimeUp_.reset();
    accepting_ = false;
    pManager_ = nullptr;
}

#ifdef TAKO_EDITOR
bool LaneInput::DrawCustomImGui()
{
    ImGui::SeparatorText("Debug Input");

    // 編集中に押すと、Play していないシーンの皿の量が変わってしまうので、Play 中だけ押せる
    const bool playing = GetOwner()->GetScene()->IsPlaying();

    ImGui::BeginDisabled(!playing || !pManager_ || !accepting_);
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
    else if (!accepting_)
    {
        ImGui::TextDisabled("(Not accepting: before GameStart or after TimeUp)");
    }

    return false;
}
#endif

void LaneInput::Deliver(Lane::Side side, uint32_t amount) const
{
    // 開始演出中と、タイムアップの後の入力は捨てる
    if (!accepting_) return;
    if (!pManager_) return;

    auto lane = pManager_->FindBySide(side);
    if (!lane) return;

    Sound::PlayOneShot(GetOwner(), "SE_CoinInsert");
    lane->ReceiveInput(amount);
}
