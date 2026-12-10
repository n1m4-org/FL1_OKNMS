#pragma once

#include <ActorRef.h>
#include <string>
#include <vector>

#include <Script.h>

#include "Source/director/Lane.h"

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

    TPROPERTY(Edit, ClampMin = 0, Speed = 0.1, Tooltip = "自動で出す間隔の最小（秒）")
    float spawnIntervalMin_ = 5.f;

    TPROPERTY(Edit, ClampMin = 0, Speed = 0.1, Tooltip = "自動で出す間隔の最大（秒）")
    float spawnIntervalMax_ = 10.f;

    TPROPERTY(Edit, Speed = 0.1, Tooltip = "かみさまを出す範囲の最小（x, y, z）。最小と最大の間からランダムに選ぶ。y は立つ高さ")
    Tako::Vector3 spawnAreaMin_ = { -15.0f, 0.0f, -10.0f };

    TPROPERTY(Edit, Speed = 0.1, Tooltip = "かみさまを出す範囲の最大（x, y, z）")
    Tako::Vector3 spawnAreaMax_ = { 15.0f, 0.0f, 10.0f };

    TPROPERTY(Edit, Speed = 0.1, Tooltip = "かみさまが徘徊する範囲の最小（x, z だけ使う）")
    Tako::Vector3 wanderAreaMin_ = { -30.0f, 0.0f, -10.0f };

    TPROPERTY(Edit, Speed = 0.1, Tooltip = "かみさまが徘徊する範囲の最大（x, z だけ使う）")
    Tako::Vector3 wanderAreaMax_ = { 30.0f, 0.0f, 20.0f };

    TPROPERTY(Edit, Tooltip = "出すかみさまのプレハブ名。この中からランダムに選ぶ")
    std::vector<std::string> kamisamaPrefabs_ = { "Kamisama1", "Kamisama2", "Kamisama3" };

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

    // kamisamaPrefabs_ からランダムに 1 つ選ぶ（空なら空文字）
    std::string SelectKamisamaPrefab() const;

    // 退場済みのかみさまを削除する
    void RemoveExited();

    // かみさまをレーンに紐づける
    void AttachToLane(Kamisama* kamisama, Lane* lane);

    bool CanSpawn() const;

    bool ShouldExit(const Kamisama& kamisama) const;

    // 待機中が 0 体なら補充し、それ以外は一定間隔で出す
    void UpdateAutoSpawn(float deltaTime);

    // 徘徊中（レーン待ち）のかみさまの数
    size_t CountWandering() const;

    // 経過時間を 0 に戻し、次に出すまでの間隔を決め直す
    void ResetSpawnTimer();

private:

    // 自動で出すまでの経過時間と、今回の間隔（秒）
    float spawnTimer_ = 0.f;
    float spawnInterval_ = 0.f;


    // Kamisama.prefab.json から Spawn した Actor のスクリプト。Actor はシーンが持つ
    std::vector<Kamisama*> kamisamas_;

    // レーンの持ち主。同じシーンに最初から置かれ Play 中は消えないので、BeginPlay で取って持っておく
    LaneManager* pLaneManager_ = nullptr;
};
