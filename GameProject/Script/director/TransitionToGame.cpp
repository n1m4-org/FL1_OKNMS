#include "TransitionToGame.h"
#include <Input.h>
#include <SceneManager.h>
#include <TransitionManager.h>
#include <system/Microcontroller/MiconMessage.h>
#include <Source/system/EventListener.h>


using namespace Tako;


void TransitionToGame::BeginPlay()
{
    auto pFuncOnMiconEvent = [this](const Event::MiconSensorOnEvent&)
    {
        OnMiconEvent();
    };

    ssOnMiconEvent_ = EventListener::GetInstance()->Subscribe<Event::MiconSensorOnEvent>(pFuncOnMiconEvent);
}

void TransitionToGame::Tick(float)
{
    if (Input::GetInstance()->TriggerKey(DIK_SPACE))
    {
        SceneManager::GetInstance()->ChangeScene("game", Tako::TransitionManager::EffectType::Fade, 2.0f);
    }
}

void TransitionToGame::OnMiconEvent()
{
    SceneManager::GetInstance()->ChangeScene("game", Tako::TransitionManager::EffectType::Fade, 2.0f);
}
