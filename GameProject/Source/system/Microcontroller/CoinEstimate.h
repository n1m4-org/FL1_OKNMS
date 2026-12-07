#pragma once

#include <cstdint>

// コインの投入時間から、投入枚数を推定する
uint32_t EstimateCoinCount(uint32_t durationMs,
                           uint32_t intervalMs,
                           uint32_t maxCount);
