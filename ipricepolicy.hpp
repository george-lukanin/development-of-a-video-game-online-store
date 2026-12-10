#pragma once

namespace game_store
{
    class IPricePolicy
    {
    public:
        virtual ~IPricePolicy() = default;

        [[nodiscard]] virtual double CalculatePrice(double price) const = 0;
    };
}