#include "CoinEstimate.h"
#include <algorithm>

uint32_t EstimateCoinCount(uint32_t durationMs, uint32_t intervalMs, uint32_t maxCount)
{
    if (durationMs == 0 || intervalMs == 0 || maxCount == 0)
        return 1;

    uint32_t coinCount = (durationMs - 1) / intervalMs + 1;
    coinCount = std::min(coinCount, maxCount);

    return coinCount;
}
