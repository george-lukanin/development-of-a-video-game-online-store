#pragma once

namespace game_store
{
    class IPricePolicy
    {
    public:
        virtual ~IPricePolicy() = default;

        virtual double CalculatePrice(double price) const = 0;
    };
}