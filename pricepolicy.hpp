#pragma once

#include "ipricepolicy.hpp"

namespace game_store
{
    class RegularPricePolicy final : public IPricePolicy
    {
    public:
        [[nodiscard]] double CalculatePrice(double price) const override
        {
            return price;
        }
    };

    class DiscountPricePolicy final : public IPricePolicy
    {
    private:
        double m_discount{};

    public:
        explicit DiscountPricePolicy(double discount)
            : m_discount{ discount }
        {
            if (discount < 0.0 || discount > 100.0)
            {
                throw std::invalid_argument("Скидка должна быть от 0 до 100 процентов.");
            }
        }

        [[nodiscard]] double CalculatePrice(double price) const override
        {
            return price * (1.0 - m_discount / 100.0);
        }
    };
}