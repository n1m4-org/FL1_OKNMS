#pragma once

#include <ActorRef.h>
#include <vector>

#include <Script.h>

class Akuryo;
class LaneManager;

/// <summary>
/// 悪霊を出してから片付けるまでを見る。
/// 出す、食べているかみさまのレーンへ向かわせる、倒されたら消す。
/// </summary>
TCLASS()
class AkuryoSpawner : public Tako::Script
{
    GENERATED_BODY()

    TPROPERTY(Edit, Required, ActorWith = "LaneManager")
    Tako::ActorRef laneManager_;

    TPROPERTY(Edit, ClampMin = 0, Speed = 0.1, Tooltip = "待ち時間")
    float waitTime_ = 10.f;

    TPROPERTY(Edit, ClampMin = 0.1, Speed = 0.1, Tooltip = "抽選間隔")
    float lotteryInterval_ = 2.f;

    TPROPERTY(Edit, ClampMin = 0, ClampMax = 1, Speed = 0.01, Tooltip = "確率")
    float spawnChance_ = 0.3f;

public:
    void BeginPlay() override;
    void Tick(float deltaTime) override;
    void LateTick(float deltaTime) override;

#ifdef TAKO_EDITOR
    bool DrawCustomImGui() override;
#endif

    void Spawn();

    /// <summary>
    /// 悪霊をまだ出せるか（数がレーンの数に達していない）
    /// </summary>
    bool CanSpawn() const;

private:
    // 待機中の悪霊を、食べているかみさまがいて悪霊のいないレーンへ向かわせる
    void AssignToLanes();

    void UpdateAutoSpawn(float deltaTime);

#ifdef TAKO_EDITOR
    void DrawAutoSpawnStatus() const;
#endif

private:
    float waitTimer_ = 0.f;
    float lotteryTimer_ = 0.f;

    bool hasLottery_ = false;
    bool lastLotteryHit_ = false;
    float lastLotteryRoll_ = 0.f;

    // Akuryo.prefab.json から Spawn した Actor のスクリプト。Actor はシーンが持つ
    std::vector<Akuryo*> akuryos_;

    // レーンの持ち主。同じシーンに最初から置かれ Play 中は消えないので、BeginPlay で取って持っておく
    LaneManager* pLaneManager_ = nullptr;
};
