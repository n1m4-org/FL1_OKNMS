#pragma once
#include <Script.h>

#include "Source/system/Microcontroller/MiconMessage.h"

/// <summary>
/// 賽銭箱コンの代わりに、キーボードでセンサーの反応を再現する（← が左、→ が右）。
/// キーを押したら ON、離したら OFF（押していた時間を ON の長さとして送る）。
/// 動くのはエディタ（Debug / Develop）だけ。
/// </summary>
TCLASS()
class SaisenBoxSimulator : public Tako::Script
{
    GENERATED_BODY()

public:

    void Tick(float deltaTime) override;

private:

    // 1 つのキーを 1 つのセンサーとして扱う
    void UpdateKey(unsigned char key,MiconIrSide side, float& heldSeconds, float deltaTime);

    // センサーが ON / OFF になったことにする
    void EmitOn(MiconIrSide side);
    void EmitOff(MiconIrSide side, uint32_t durationMs);

    float leftHeldSeconds_  = 0.0f;   // ← を押している時間
    float rightHeldSeconds_ = 0.0f;   // → を押している時間
};
