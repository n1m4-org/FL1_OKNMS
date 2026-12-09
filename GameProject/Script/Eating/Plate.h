#pragma once
#include <deque>
#include <optional>

#include "Script.h"

#include "ActorRef.h"
#include "Source/system/EventSubscription.h"
#include "Source/system/Microcontroller/MiconMessage.h"

/// <summary>
/// レーンごとの皿。賽銭がどれだけ溜まったか、どれくらい取ったのかをここで処理する。
/// 溜まっている量と同じ枚数のコインを、皿の上に出す。
/// </summary>
TCLASS()
class Plate : public Tako::Script {
    GENERATED_BODY()

    TPROPERTY(Edit, ClampMin=0, Speed=0.1)
    float amount_ = 1.0f;

    TPROPERTY(Edit, Tooltip = "この皿に入るセンサーの側")
    MiconIrSide side_ = MiconIrSide::Left;

    TPROPERTY(Edit, Speed = 0.1, Tooltip = "コインを落とす高さ（皿の位置から）")
    float dropHeight_ = 3.f;

    TPROPERTY(Edit, ClampMin = 0, Speed = 0.05, Tooltip = "コインを落とす範囲の半径（皿の中心から）")
    float dropRadius_ = 1.2f;

    // 皿の上に出しているコイン。古い順
    std::deque<Tako::ActorRef> coins_;

    std::optional<EventSubscription> subscription_;

public:
    void BeginPlay() override;

    void Tick(float deltaTime) override;

    /** @brief 皿から取る
     * @param amount 取りたい量(希望)
     * @return 実際に取れた量(現実)
     */
    float Take(float amount);

private:
    /** @brief コインを 1 枚、皿の上に落とす */
    void DropCoin();
};
