#include "TransitionToGame.h"
#include <Input.h>
#include <SceneManager.h>
#include <TransitionManager.h>


using namespace Tako;


void TransitionToGame::Tick(float)
{
    if (Input::GetInstance()->TriggerKey(DIK_SPACE))
    {
        SceneManager::GetInstance()->ChangeScene("game", Tako::TransitionManager::EffectType::Fade, 2.0f);
    }
}
