#pragma once

#include <optional>
#include <string_view>

#include "MiconMessage.h"


class MiconParser
{
public:

    MiconParser() = default;
    ~MiconParser() = default;

    /// マイコンから届いた 1 行を解析する（改行は含まない）
    /// "IRL ON" → MiconSensorOnEvent{ Left }
    /// "IRR 50" → MiconSensorOffEvent{ Right, 50 }
    /// 解釈できなければ nullopt
    static std::optional<MiconMessage> Parse(std::string_view line);
};
