#pragma once
#include <cstdint>
#include <deque>

#include <ActorRef.h>
#include "Script.h"

/// <summary>
/// レーンごとの皿。賽銭がどれだけ溜まったか、どれくらい取ったのかをここで処理する。
/// 入ったコインを皿の上に出し、食べられて減った分を消す。
/// </summary>
TCLASS()
class Plate : public Tako::Script {
    GENERATED_BODY()

    TPROPERTY(Edit, ClampMin=0)
    uint32_t amount_ = 1;

    TPROPERTY(Edit, Speed = 0.1, Tooltip = "コインを落とす高さ（皿の位置から）")
    float dropHeight_ = 3.f;

    TPROPERTY(Edit, ClampMin = 0, Speed = 0.05, Tooltip = "コインを落とす範囲の半径（皿の中心から）")
    float dropRadius_ = 1.2f;

    // 皿の上に出しているコイン。古い順
    std::deque<Tako::ActorRef> coins_;

    // 皿の上に出しておきたいコインの枚数。最初の量のぶんは出さないので、Add で入った分だけ数える
    size_t coinTarget_ = 0;

public:
    void BeginPlay() override;
    void EndPlay() override;

    void Tick(float deltaTime) override;

    /** @brief 皿に盛る
     *  @param amount 盛る量
     */
    void Add(uint32_t amount);

    /** @brief 皿から取る
     * @param amount 取りたい量(希望)
     * @return 実際に取れた量(現実)
     */
    uint32_t Take(uint32_t amount);

    /** @brief 皿に賽銭が残っているか */
    bool HasOffering() const { return amount_ > 0.0f; }

    uint32_t GetAmount() const { return amount_; }

private:
    /** @brief コインを 1 枚、皿の上に落とす */
    void DropCoin();

    /** @brief 一番古いコインを 1 枚消す */
    void RemoveOldestCoin();
};
