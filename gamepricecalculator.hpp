#pragma once

#include "ipricepolicy.hpp"

#include <memory>
#include <stdexcept>

namespace game_store
{
    class GamePriceCalculator
    {
    private:
        std::unique_ptr<IPricePolicy> m_policy{};

    public:
        explicit GamePriceCalculator(std::unique_ptr<IPricePolicy> policy)
            : m_policy{ std::move(policy) }
        {
            if (!m_policy)
            {
                throw std::invalid_argument("Стратегия расчёта цены не задана.");
            }
        }

        ~GamePriceCalculator() noexcept = default;

        GamePriceCalculator(const GamePriceCalculator&) = delete;

        GamePriceCalculator& operator=(const GamePriceCalculator&) = delete;

        GamePriceCalculator(GamePriceCalculator&&) noexcept = default;

        GamePriceCalculator& operator=(GamePriceCalculator&&) noexcept = default;

        void SetPolicy(std::unique_ptr<IPricePolicy> policy)
        {
            if (!policy)
            {
                throw std::invalid_argument("Нельзя установить пустую стратегию.");
            }

            m_policy = std::move(policy);
        }

        [[nodiscard]] double Calculate(double price) const
        {
            return m_policy->CalculatePrice(price);
        }
    };
}