#pragma once
#include "Script.h"
#include <ColorFunc.h>

/// <summary>
/// 鳥居を光らせるためのクラス
/// </summary>
TCLASS()
class Torii : public Tako::Script
{
    GENERATED_BODY()

public: //メンバー関数
    void BeginPlay() override;

    void Tick(float deltaTime) override;

private: //メンバー変数
    TPROPERTY(Edit, HDR)
    Tako::Color glowColor_ = {};
};
