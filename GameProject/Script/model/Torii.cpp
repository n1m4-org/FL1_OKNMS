#include "Torii.h"
#include "Actor.h"
#include <MeshComponent.h>
#include <Object3d.h>

using namespace Tako;

void Torii::BeginPlay()
{
}

void Torii::Tick([[maybe_unused]] float deltaTime)
{
    auto mc = GetOwner()->GetComponent<MeshComponent>();
    if (!mc) return;

    mc->GetObject3d()->SetMaterialColor(glowColor_);
}
