#pragma once

#include <iostream>

namespace game_store
{
    class GamePrice
    {
    private:
        double m_amount{};

    public:
        explicit GamePrice(double amount = 0.0) : m_amount{ amount < 0.0 ? 0.0 : amount }
        {
        }

        [[nodiscard]] double GetAmount() const
        {
            return m_amount;
        }

        GamePrice operator+(const GamePrice& other) const
        {
            return GamePrice(m_amount + other.m_amount);
        }

        GamePrice& operator+=(const GamePrice& other)
        {
            m_amount += other.m_amount;

            return *this;
        }

        bool operator==(const GamePrice& other) const
        {
            return m_amount == other.m_amount;
        }

        friend std::ostream& operator<<(std::ostream& output, const GamePrice& price)
        {
            output << price.m_amount << " руб.";

            return output;
        }
    };
}