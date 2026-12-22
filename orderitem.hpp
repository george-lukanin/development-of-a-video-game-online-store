#pragma once

#include <string>

namespace game_store
{
    class OrderItem
    {
        int m_gameId;

        std::string m_gameTitle;

        double m_price;

    public:
        OrderItem(int gameId, std::string title, double price);

        int GetGameId() const;

        const std::string& GetGameTitle() const;

        double GetPrice() const;
    };
}