#pragma once

#include <ActorRef.h>
#include <array>
#include <vector>
#include <memory>
#include <Script.h>

#include "Source/director/Lane.h"

/// <summary>
/// レーンの持ち主。シーンに 1 つ置き、ほかのスクリプトは ActorRef でここからレーンを引く。
/// レーンは Awake で作るので、ほかのスクリプトは BeginPlay から使える
/// </summary>
TCLASS(Order = -2)
class LaneManager : public Tako::Script
{
    GENERATED_BODY()

    TPROPERTY(Edit, Required, ActorWith = "Plate")
    Tako::ActorRef plateLeft_;

    TPROPERTY(Edit, Required, ActorWith = "Plate")
    Tako::ActorRef plateRight_;

    std::vector<Akuryo*> akuryos_;

public:
    using Lanes = std::array<std::unique_ptr<Lane>, static_cast<size_t>(Lane::Side::Count)>;

    void Awake() override;

    void Tick(float deltaTime) override;

    void LateTick(float deltaTime) override;

#ifdef TAKO_EDITOR
    bool DrawCustomImGui() override;
#endif

    /// <summary>
    /// side のレーン。範囲外か、まだ作っていなければ nullptr
    /// </summary>
    Lane* FindBySide(Lane::Side side) const;

    /// <summary>
    /// 全部のレーン（Side の順）。要素が nullptr のこともある
    /// </summary>
    const Lanes& GetLanes() const { return lanes_; }

    void SpawnAkuryo();

    /// <summary>
    /// 悪霊をまだ出せるか（数がレーンの数に達していない）
    /// </summary>
    bool CanSpawnAkuryo() const;

private:
    void SetupLane(Lane::Side side, const Tako::Vector3& position, const Tako::ActorRef& plateRef);

private:
    Lanes lanes_;
};
