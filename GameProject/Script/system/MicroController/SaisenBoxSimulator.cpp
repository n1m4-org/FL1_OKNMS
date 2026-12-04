#include "SaisenBoxSimulator.h"

#include <Input.h>

#include "Source/system/EventListener.h"
#include <utility/GameLog.h>

void SaisenBoxSimulator::Tick([[maybe_unused]] float deltaTime)
{
#ifdef TAKO_EDITOR
    if (Tako::Input::GetInstance()->TriggerKey(DIK_LEFT))
    {
        Emit(MiconIrSide::Left);
    }
    if (Tako::Input::GetInstance()->TriggerKey(DIK_RIGHT))
    {
        Emit(MiconIrSide::Right);
    }
#endif // TAKO_EDITOR
}

void SaisenBoxSimulator::Emit(MiconIrSide side)
{
    EventListener::GetInstance()->Publish(Event::MiconSensorEvent{ side });
    GameLog::Info(*this, "Simulated sensor: {}", side == MiconIrSide::Left ? "Left" : "Right");
}
