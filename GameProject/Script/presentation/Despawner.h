#pragma once

#include <Script.h>
#include <string>

TCLASS()
class Despawner : public Tako::Script
{
    GENERATED_BODY()

public:
    void Despawn(float delay = 0.0f);
    bool IsDespawning() const { return isDespawning_; }

private:
    void StartDespawn();
    TPROPERTY(Edit, Asset = "AnimationClip", Tooltip = "破壊時に再生するアニメーション名（空欄なら再生しない）")
    std::string clipName_ = "";

    bool isDespawning_ = false;
};
