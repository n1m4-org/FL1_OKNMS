#include "MiconParse.h"

#include <charconv>

namespace
{
    constexpr std::string_view kIrLeft  = "IRL";   // 左の赤外線センサー
    constexpr std::string_view kIrRight = "IRR";   // 右の赤外線センサー
    constexpr std::string_view kIrOn    = "ON";    // ON になった（OFF のときは代わりに ON の長さ(ms)が来る）

    /// "IRL" / "IRR" を左右に変換する
    std::optional<MiconIrSide> ParseSide(std::string_view token)
    {
        if (token == kIrLeft)  return MiconIrSide::Left;
        if (token == kIrRight) return MiconIrSide::Right;
        return std::nullopt;
    }

    /// 全体が 10 進の数字なら値を返す（"50" は OK、"50a" や "" は失敗）
    std::optional<uint32_t> ParseUInt(std::string_view token)
    {
        uint32_t value = 0;
        const char* first = token.data();
        const char* last  = token.data() + token.size();
        auto [ptr, ec] = std::from_chars(first, last, value);
        if (ec != std::errc{} || ptr != last)
        {
            return std::nullopt;
        }
        return value;
    }
}

std::optional<MiconMessage> MiconParser::Parse(std::string_view line)
{
    // "<センサー> <ON or INT>" 
    const size_t space = line.find(' ');
    if (space == std::string_view::npos)
    {
        return std::nullopt;
    }
    const std::string_view sideToken  = line.substr(0, space);
    const std::string_view valueToken = line.substr(space + 1);

    const auto side = ParseSide(sideToken);
    if (!side)
    {
        return std::nullopt;
    }

    if (valueToken == kIrOn)
    {
        return Event::MiconSensorOnEvent{ *side };
    }

    if (const auto duration = ParseUInt(valueToken))
    {
        return Event::MiconSensorOffEvent{ *side, *duration };
    }

    return std::nullopt;
}
