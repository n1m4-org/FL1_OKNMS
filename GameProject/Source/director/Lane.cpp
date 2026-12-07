#include "Lane.h"

#include "Eating/Plate.h"
#include "Entity/Akuryo.h"

void Lane::Initialize(const Tako::Vector3& position, Plate* plate, Side side)
{
    pKamisama_ = nullptr;
    pAkuryo_ = nullptr;
    position_ = position;
    pPlate_ = plate;
    side_ = side;
}

void Lane::AttachKamisama(Kamisama* kamisama)
{
    if (!kamisama)
        return;

    pKamisama_ = kamisama;
}

void Lane::DetachKamisama()
{
    pKamisama_ = nullptr;
}

void Lane::AttachAkuryo(Akuryo* akuryo)
{
    if (pAkuryo_) return;

    pAkuryo_ = akuryo;
}

void Lane::DetachAkuryo()
{
    pAkuryo_ = nullptr;
}

void Lane::ReceiveInput(float amount) const
{    
    if (pAkuryo_ && pAkuryo_->IsPossessed())
    {
        pAkuryo_->TakeDamage();
        return;
    }

    if(!pPlate_) return;

    pPlate_->Add(amount);
}

