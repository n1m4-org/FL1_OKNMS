#include "GameFlowInGame.h"

#include <system/EventListener.h>
#include <event/GameFlowEvent.h>

void GameFlowInGame::Begin()
{
    EventListener::GetInstance()->Publish(Event::GameStart());
}
