#pragma once

namespace game_store
{
    class DigitalLicense
    {
        int m_buyerId;

        int m_gameId;

        int m_orderId;

    public:
        DigitalLicense(int buyerId, int gameId, int orderId);

        int GetBuyerId() const;

        int GetGameId() const;

        int GetOrderId() const;
    };
}