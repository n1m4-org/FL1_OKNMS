#include "ScoreManager.h"

#include <system/score/ScoreView.h>
#include <Actor.h>

#include <utility/imgui/ImWidgetWrapper.h>
#include <Source/system/EventListener.h>
#include <utility/GameLog.h>
#include <system/score/PointTable.h>


void ScoreManager::BeginPlay()
{
    ssPointAction_ = EventListener::GetInstance()->Subscribe<Event::ScoreAction>(
        std::bind(&ScoreManager::OnPointAction, this, std::placeholders::_1)
    );
}

#ifdef TAKO_EDITOR
bool ScoreManager::DrawCustomImGui()
{
    static int amount = 0;
    ImGui::InputInt("##scoreInput", &amount);
    ImGui::SameLine();
    bool add = ImGui::ButtonColored("Add", Tako::ColorHSV(0.33f, 0.7f, 0.7f, 1.0f));
    ImGui::SameLine();
    bool sub = ImGui::ButtonColored("Subtract", Tako::ColorHSV(0.66f, 0.7f, 0.7f, 1.0f));

    if (add)
    {
        AddScore(amount);
    }
    if (sub)
    {
        SubtractScore(amount);
    }

    return add || sub;
}
#endif // TAKO_EDITOR

void ScoreManager::AddScore(uint32_t value)
{
    if (value == 0) return;

    score_ += value;
    ApplyToView();
}

void ScoreManager::SubtractScore(uint32_t value)
{
    if (value == 0) return;

    score_ -= std::min(value, score_);
    ApplyToView();
}

void ScoreManager::ApplyToView()
{
    auto pActor = GetOwner()->Resolve(viewActor_);
    if (!pActor) return;

    auto pScript = pActor->GetScript<ScoreView>();
    if (!pScript) return;

    pScript->Apply(score_);
}

void ScoreManager::OnPointAction(Event::ScoreAction e)
{
    auto pActor = GetOwner()->Resolve(pointTableActor_);
    if (!pActor)
    {
        GameLog::Error(*this, "ScoreManager::OnPointAction: PointTable actor is not resolved.");
        return;
    }

    auto point = pActor->GetScript<PointTable>()->Get(e.action);
    if (point.has_value())
    {
        AddScore(*point);
    }
}
