#pragma once

#include <Script.h>
#include <type/Combo.h>
#include <ActorRef.h>
#include <utility/Sound.h>
#include <optional>

#include <Source/system/EventListener.h>
#include <Source/event/ScoreEvent.h>
#include <Source/event/KamisamaEvent.h>

TCLASS()
class ComboManager : public Tako::Script
{
    GENERATED_BODY()

public:

    void BeginPlay() override;
    void EndPlay() override;

    void AddCombo(uint32_t val = 1u);

    // 0 のままのリセットは「途切れた」ではないので鳴らさない
    void ResetCombo();

private:
    void ApplyToView();

    Combo combo_ = 0;

    TPROPERTY(Edit, Required, ActorWith = "ComboView", Tooltip = "スコア表示用のActor")
        Tako::ActorRef viewActor_;


    std::optional<EventSubscription> ssScoreAction_;
    std::optional<EventSubscription> ssAngry_;
};
