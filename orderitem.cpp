#include "orderitem.hpp"
#include <utility>

namespace game_store
{
    OrderItem::OrderItem(int gameId, std::string title, double price) :
        m_gameId(gameId),
        m_gameTitle(std::move(title)),
        m_price(price) {}

    int OrderItem::GetGameId() const
    {
        return m_gameId;
    }

    const std::string& OrderItem::GetGameTitle() const
    {
        return m_gameTitle;
    }

    double OrderItem::GetPrice() const
    {
        return m_price;
    }
}