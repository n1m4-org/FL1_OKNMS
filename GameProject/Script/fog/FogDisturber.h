#pragma once
#include "ActorRef.h"
#include "Script.h"
#include "Vector3.h"

/// <summary>
/// 付けた Actor の居る所と動いた跡を、地面の霧（GroundFog）に付ける。触れている所の霧を晴らし、動いた向きへ引きずる
/// </summary>
TCLASS()
class FogDisturber : public Tako::Script {
    GENERATED_BODY()

public: //メンバー関数
    void BeginPlay() override;

    void LateTick(float deltaTime) override;

    void OnActiveChanged(bool active) override;

private: //メンバー変数
    TPROPERTY(Edit, Tooltip = "かき乱す霧（GroundFog の付いた Actor）。空なら、シーンの中の GroundFog を探す")
    Tako::ActorRef fog_;
    TPROPERTY(Edit, Tooltip = "Actor の位置から、この距離（m）まで効く", ClampMin = 0.05, Speed = 0.05)
    float          radius_ = 0.8f;
    TPROPERTY(Edit, Tooltip = "触れている所の霧を晴らす強さ（1 秒あたり）。止まっていても晴らし続ける", ClampMin = 0, Speed = 0.1)
    float          clear_  = 8.0f;
    TPROPERTY(Edit, Tooltip = "動いた向きへ霧を引きずる強さ（1 秒あたり）", ClampMin = 0, Speed = 0.5)
    float          drag_   = 6.0f;
    TPROPERTY(Edit, Tooltip = "霧の底から、この高さ（m）まで離れると効かなくなる", ClampMin = 0.1, Speed = 0.1)
    float          reach_  = 1.2f;

    Tako::ActorRef resolved_{};           ///< 実際にかき乱す霧（fog_ が指す物か、BeginPlay でシーンから探した物）
    Tako::Vector3  previous_{};           ///< 前のフレームの位置
    Tako::Vector3  velocity_{};           ///< ならした速度
    bool           hasPrevious_ = false;
};
