#include "SaisenBoxSimulator.h"

#include <Input.h>

#include "Source/system/EventListener.h"
#include <utility/GameLog.h>

namespace
{
    const char* ToString(MiconIrSide side)
    {
        return side == MiconIrSide::Left ? "Left" : "Right";
    }
}

void SaisenBoxSimulator::Tick([[maybe_unused]] float deltaTime)
{
#ifdef TAKO_EDITOR
    UpdateKey(DIK_LEFT,  MiconIrSide::Left,  leftHeldSeconds_,  deltaTime);
    UpdateKey(DIK_RIGHT, MiconIrSide::Right, rightHeldSeconds_, deltaTime);
#endif // TAKO_EDITOR
}

void SaisenBoxSimulator::UpdateKey(unsigned char key,MiconIrSide side, float& heldSeconds, float deltaTime)
{
    auto* input = Tako::Input::GetInstance();

    if (input->TriggerKey(key))
    {
        heldSeconds = 0.0f;
        EmitOn(side);
    }
    else if (input->PushKey(key))
    {
        heldSeconds += deltaTime;
    }
    else if (input->ReleaseKey(key))
    {
        EmitOff(side, static_cast<uint32_t>(heldSeconds * 1000.0f));
    }
}

void SaisenBoxSimulator::EmitOn(MiconIrSide side)
{
    EventListener::GetInstance()->Publish(Event::MiconSensorOnEvent{ side });
    GameLog::Info(*this, "Simulated sensor ON: {}", ToString(side));
}

void SaisenBoxSimulator::EmitOff(MiconIrSide side, uint32_t durationMs)
{
    EventListener::GetInstance()->Publish(Event::MiconSensorOffEvent{ side, durationMs });
    GameLog::Info(*this, "Simulated sensor OFF: {} ({} ms)", ToString(side), durationMs);
}
