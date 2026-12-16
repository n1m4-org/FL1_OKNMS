#include "Despawner.h"
#include <utility/GameLog.h>

// TakoEngine
#include <Actor.h>
#include <MeshComponent.h>
#include <Object3d.h>
#include <AnimationPlayer.h>

using namespace Tako;

void Despawner::Despawn(float delay)
{
    if (isDespawning_)
    {
        GameLog::Warning(*this, "すでに Despawn() が呼ばれています");
        return;
    }

    isDespawning_ = true;

    if (delay <= 0.0f)
    {
        StartDespawn();
        return;
    }

    SetTimer(delay, [this] { StartDespawn(); });
}

void Despawner::StartDespawn()
{
    auto* pOwner = GetOwner();
    auto* meshComp = pOwner->GetComponent<Tako::MeshComponent>();
    const auto* clip = AnimationClip::Find(clipName_);

    // メッシュコンポーネントが存在しない、または指定されたアニメーションが見つからない場合
    // オーナーを破棄して終了
    if (!meshComp || !clip)
    {
        pOwner->Destroy();
        return;
    }

    // 破棄時のアニメーションを再生し、アニメーションが終了したらオーナーを破棄する
    meshComp->GetObject3d()->GetAnimator().Play(clipName_);
    SetTimer(clip->GetDuration(), [this] { GetOwner()->Destroy(); });
}
