#pragma once

#include <concepts>
#include <cstddef>
#include <type_traits>

namespace game_store
{
    template <typename T>
    concept Numeric = std::is_arithmetic_v<T>;

    template <Numeric T, std::size_t Size>
    [[nodiscard]] double CalculateAverage(const T(&values)[Size])
    {
        double sum = 0.0;

        for (const T& value : values)
        {
            sum += static_cast<double>(value);
        }

        return sum / static_cast<double>(Size);
    }
}