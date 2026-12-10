#include "GameBGM.h"
#include "Actor.h"
#include "AudioSourceComponent.h"

void GameBGM::BeginPlay() {
	Tako::AudioSourceComponent* audioSource = GetOwner()->GetComponent<Tako::AudioSourceComponent>();
	if (audioSource) {
		audioSource->Play();
	}
}

void GameBGM::Tick([[maybe_unused]] float deltaTime) {
}
