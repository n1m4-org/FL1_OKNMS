#pragma once
#include <Reflection.h>

TENUM()
enum class MiconIrSide
{
    Left,
    Right,
};

namespace Event
{
    struct MiconSensorEvent
    {
        MiconIrSide side;
    };
};