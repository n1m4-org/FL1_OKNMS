#include "ComboManager.h"
#include <Actor.h>
#include <system/combo/ComboView.h>
#include <event/TimeLimitEvent.h>


void ComboManager::BeginPlay()
{
    auto pListener = EventListener::GetInstance();
    ssScoreAction_ = pListener->Subscribe<Event::ScoreAction>([this](const Event::ScoreAction& e)
    {
        if (e.action == PointAction::SatisfiedGod)
            AddCombo();
    });

    ssAngry_ = pListener->Subscribe<Event::KamisamaAngry>([this](const Event::KamisamaAngry& e)
    {
        ResetCombo();
    });
}

void ComboManager::EndPlay()
{
    ssScoreAction_.reset();
    ssAngry_.reset();
}

void ComboManager::ApplyToView()
{
    auto pActor = GetOwner()->Resolve(viewActor_);
    if (!pActor) return;

    auto pScript = pActor->GetScript<ComboView>();
    if (!pScript) return;

    pScript->Apply(combo_);
}

void  ComboManager::AddCombo(uint32_t val)
{
    combo_ += val;
    timeBonusCombo_ += val;
    Sound::Play(GetOwner(), "SE_ComboAdd");
    ApplyToView();
}

void ComboManager::ResetCombo()
{
    if (combo_ > 0)
        Sound::Play(GetOwner(), "SE_ComboBreak");

    combo_ = 0;
    ApplyToView();
}

void ComboManager::Tick(float deltaTime)
{
    if (!combosPerTimeBonus_ || !timeBonusCombo_) return;

    if (timeBonusCombo_ % combosPerTimeBonus_ == 0)
    {
        // タイムボーナスを送信する
        EventListener::GetInstance()->Publish(Event::ClaimTimeBonus{ timeBonus_ });

        // タイムボーナス用のコンボ数を減らす
        timeBonusCombo_ -= combosPerTimeBonus_;
    }
}
