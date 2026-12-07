#pragma once

#include <cstdint>
#include <variant>

enum class MiconIrSide
{
    Left,
    Right,
};

namespace Event
{
    /// 赤外線センサーが ON になった（マイコンから "IRL ON" / "IRR ON"）
    struct MiconSensorOnEvent
    {
        MiconIrSide side;       // センサーの左右
    };

    /// 赤外線センサーが OFF になった（マイコンから "IRL 50" / "IRR 50"）
    struct MiconSensorOffEvent
    {
        MiconIrSide side;       // センサーの左右
        uint32_t durationMs;    // ON だった長さ（ミリ秒）
    };
};

/// マイコンから届く 1 行を解析した結果
using MiconMessage = std::variant<Event::MiconSensorOnEvent, Event::MiconSensorOffEvent>;
