#pragma once

#include "orderitem.hpp"
#include <vector>

namespace game_store
{
    enum class OrderStatus
    {
        PendingPayment, Paid, Cancelled
    };

    class Order
    {
        inline static int s_nextId = 1;

        int m_id;

        int m_buyerId;

        std::vector<OrderItem> m_items;

        double m_total;

        OrderStatus m_status;

    public:
        Order(int buyerId, const std::vector<OrderItem>& items);

        int GetId() const;

        int GetBuyerId() const;

        double GetTotal() const;

        OrderStatus GetStatus() const;

        const std::vector<OrderItem>& GetItems() const;

        void MarkPaid();

        bool Cancel();
    };
}