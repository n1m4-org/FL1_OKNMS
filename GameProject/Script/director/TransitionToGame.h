#pragma once


#include <Script.h>

TCLASS()
class TransitionToGame : public Tako::Script
{
    GENERATED_BODY()

public:
    void Tick(float deltaTime) override;

private:
};
