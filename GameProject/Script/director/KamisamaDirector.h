#pragma once

#include <ActorRef.h>
#include <vector>

#include <Script.h>

#include "Source/Director/Lane.h"

class Kamisama;
class LaneManager;

/// <summary>
/// かみさまの出現、退場管理を行うクラス。
/// Kamisama の Tick より先にレーンを割り当てるので、呼ぶ順を前にしている
/// </summary>
TCLASS(Order = -1)
class KamisamaDirector : public Tako::Script
{
    GENERATED_BODY()

    TPROPERTY(Edit, Required, ActorWith = "LaneManager")
    Tako::ActorRef laneManager_;

public:
    void BeginPlay() override;
    void Tick(float deltaTime) override;
    void LateTick(float deltaTime) override;

#ifdef TAKO_EDITOR
    bool DrawCustomImGui() override;
#endif

private:

    // かみさまを出現させる
    Kamisama* Spawn();

    // 退場済みのかみさまを削除する
    void RemoveExited();

    // かみさまをレーンに紐づける
    void AttachToLane(Kamisama* kamisama, Lane* lane);

    bool CanSpawn() const;

    bool ShouldExit(const Kamisama& kamisama) const;

private:

    // Kamisama.prefab.json から Spawn した Actor のスクリプト。Actor はシーンが持つ
    std::vector<Kamisama*> kamisamas_;

    // レーンの持ち主。同じシーンに最初から置かれ Play 中は消えないので、BeginPlay で取って持っておく
    LaneManager* pLaneManager_ = nullptr;
};
