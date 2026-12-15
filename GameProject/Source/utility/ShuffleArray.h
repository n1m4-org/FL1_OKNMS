#pragma once
#include <vector>
#include <RandomEngine.h>
#include <utility>

template <typename T>
inline void ShuffleArray(std::vector<T>& array)
{
    auto pRand = Tako::RandomEngine::GetInstance();

    // Fisher-Yatesアルゴリズムを使用して配列をシャッフルする
    for (size_t i = 0; i < array.size(); ++i)
    {
        size_t j = pRand->GetInt(0, static_cast<int>(array.size() - 1));
        std::swap(array[i], array[j]);
    }
}

