#pragma once
#include <vector>

#include "Script.h"

namespace Tako { class Actor; }

/// <summary>
/// レーンごとの皿。賽銭がどれだけ溜まったか、どれくらい取ったのかをここで処理する。
/// </summary>
TCLASS()
class Plate : public Tako::Script {
    GENERATED_BODY()

    TPROPERTY(Edit, ClampMin=0, Speed=0.1)
    float amount_ = 1.0f;

    std::vector<Tako::Actor*> coins_;

public:
    void EndPlay() override;

    /** @brief 皿に盛る
     *  @param amount 盛る量
     */
    void Add(float amount);

    /** @brief 皿から取る
     * @param amount 取りたい量(希望)
     * @return 実際に取れた量(現実)
     */
    float Take(float amount);

private:
    /// 皿の上にコインを count 枚出す
    void Spawn(int count);

    /// 皿に残っている量より多いコインを、古いものから消す
    void Despawn();
};
