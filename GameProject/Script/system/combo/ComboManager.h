#pragma once

#include <Script.h>
#include <type/Combo.h>
#include <ActorRef.h>
#include <utility/Sound.h>

TCLASS()
class ComboManager : public Tako::Script
{
    GENERATED_BODY()

public:
    void AddCombo(uint32_t val = 1u) { combo_ += val; Sound::Play(GetOwner(), "SE_ComboAdd"); }
    // 0 のままのリセットは「途切れた」ではないので鳴らさない
    void ResetCombo() { if (combo_ > 0) Sound::Play(GetOwner(), "SE_ComboBreak"); combo_ = 0; }

private:
    void ApplyToView();

    Combo combo_ = 0;

    TPROPERTY(Edit, Required, ActorWith = "ComboView", Tooltip = "スコア表示用のActor")
    Tako::ActorRef viewActor_;
};
