#include "GameFlowInGame.h"

#include <system/EventListener.h>
#include <event/GameFlowEvent.h>
#include <event/TimeLimitEvent.h>
#include <utility/Sound.h>

void GameFlowInGame::Begin()
{
    auto* listener = EventListener::GetInstance();
    listener->Publish(Event::GameStart());
    Sound::Play(GetContext().pOwner, "BGM_Game");

    /// 制限時間を終えたら次のフローに遷移
    auto funcOnTimeUp = [this](const Event::TimeUp&)
    {
        GoNextFlow();
    };
    ssTimeUp_ = listener->Subscribe<Event::TimeUp>(funcOnTimeUp);
}
