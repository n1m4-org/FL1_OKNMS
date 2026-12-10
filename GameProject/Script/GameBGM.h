#pragma once
#include "Script.h"

/// <summary>
/// 
/// </summary>
TCLASS()
class GameBGM : public Tako::Script {
    GENERATED_BODY()

public: //メンバー関数
    void BeginPlay() override;

    void Tick(float deltaTime) override;

private: //メンバー変数
};
