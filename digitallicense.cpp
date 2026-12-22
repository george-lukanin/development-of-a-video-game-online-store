#include "digitallicense.hpp"

namespace game_store
{
    DigitalLicense::DigitalLicense(int buyerId, int gameId, int orderId) :
        m_buyerId(buyerId),
        m_gameId(gameId),
        m_orderId(orderId) {}

    int DigitalLicense::GetBuyerId() const
    {
        return m_buyerId;
    }

    int DigitalLicense::GetGameId() const
    {
        return m_gameId;
    }

    int DigitalLicense::GetOrderId() const
    {
        return m_orderId;
    }
}