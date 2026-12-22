#pragma once

#include "ipricepolicy.hpp"

namespace game_store
{
    class RegularPricePolicy final : public IPricePolicy
    {
    public:
        double CalculatePrice(double price) const override;
    };
}