#include "Sound.h"

#include <Actor.h>
#include <AudioSourceComponent.h>
#include <BaseScene.h>
#include <utility/GameLog.h>

#include <string_view>

namespace
{
    constexpr std::string_view kSharedActorName = "Sound";

    Tako::AudioSourceComponent* Find(const Tako::Actor* from, const std::string& name)
    {
        if (!from) return nullptr;

        Tako::Component* component = from->FindComponent(name);
        if (!component && from->GetScene())
        {
            if (const Tako::Actor* shared = from->GetScene()->FindActor(kSharedActorName))
            {
                component = shared->FindComponent(name);
            }
        }

        if (!component || !component->IsA<Tako::AudioSourceComponent>())
        {
            GameLog::Warning(*from, "Audio Source \"{}\" is not found.", name);
            return nullptr;
        }
        return static_cast<Tako::AudioSourceComponent*>(component);
    }
}

void Sound::Play(const Tako::Actor* from, const std::string& name)
{
    if (auto* source = Find(from, name)) source->Play();
}

void Sound::PlayOneShot(const Tako::Actor* from, const std::string& name)
{
    if (auto* source = Find(from, name)) source->PlayOneShot();
}

void Sound::Stop(const Tako::Actor* from, const std::string& name)
{
    if (auto* source = Find(from, name)) source->Stop();
}
