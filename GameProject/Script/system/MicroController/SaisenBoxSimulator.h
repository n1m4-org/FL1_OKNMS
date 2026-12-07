#pragma once
#include <Script.h>

#include "Source/system/Microcontroller/MiconMessage.h"

/// <summary>
/// 賽銭箱コンの代わりに、キーボードでセンサーの反応を再現する（← が左、→ が右）。
/// 動くのはエディタ（Debug / Develop）だけ。
/// </summary>
TCLASS()
class SaisenBoxSimulator : public Tako::Script
{
    GENERATED_BODY()

public:

    void Tick(float deltaTime) override;

private:

    // センサーが 1 回反応したことにする
    void Emit(MiconIrSide side);

};
