#pragma once


#include <Script.h>
#include <system/EventSubscription.h>
#include <optional>

TCLASS()
class TransitionToGame : public Tako::Script
{
    GENERATED_BODY()

public:
    void BeginPlay() override;
    void Tick(float deltaTime) override;

private:
    void OnMiconEvent();
    std::optional<EventSubscription> ssOnMiconEvent_;
};
