#include "Lane.h"

void Lane::Initialize(const Tako::Vector3& position, Plate* plate, Side side)
{
    pKamisama_ = nullptr;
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
