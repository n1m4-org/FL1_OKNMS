#pragma once

#include <Script.h>
#include <type/Score.h>
#include <ActorRef.h>
#include <Source/system/EventSubscription.h>
#include <Source/event/ScoreEvent.h>
#include <optional>

TCLASS()
class ScoreManager : public Tako::Script
{
    GENERATED_BODY()

public:
    void BeginPlay() override;

#ifdef TAKO_EDITOR
    bool DrawCustomImGui() override;
#endif // TAKO_EDITOR

    void AddScore(uint32_t value);
    void SubtractScore(uint32_t value);

    Score GetScore() const { return score_; }

private:
    void ApplyToView();
    void OnPointAction(Event::ScoreAction e);

    TPROPERTY(Edit, Required, ActorWith = "ScoreView", Tooltip = "スコア表示用のActor")
    Tako::ActorRef viewActor_;

    TPROPERTY(Edit, Required, ActorWith = "PointTable", Tooltip = "ポイントテーブル アクタ")
    Tako::ActorRef pointTableActor_;

    Score score_ = 0;
    std::optional<EventSubscription> ssPointAction_;
};
