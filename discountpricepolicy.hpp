#pragma once

#include "ipricepolicy.hpp"

namespace game_store
{
    class DiscountPricePolicy final : public IPricePolicy
    {
        double m_percent;

    public:
        explicit DiscountPricePolicy(double percent);

        double CalculatePrice(double price) const override;
    };
}