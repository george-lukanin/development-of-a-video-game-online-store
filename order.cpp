#include "order.hpp"
#include "gamestoreexception.hpp"

namespace game_store
{
    Order::Order(int buyerId, const std::vector<OrderItem>& items) :
        m_id(s_nextId++),
        m_buyerId(buyerId),
        m_items(items),
        m_total(0),
        m_status(OrderStatus::PendingPayment)
    {
        if (items.empty())
            throw GameStoreException("Нельзя оформить пустую корзину.");

        for (const auto& item : items) m_total += item.GetPrice();
    }

    int Order::GetId() const
    {
        return m_id;
    }

    int Order::GetBuyerId() const
    {
        return m_buyerId;
    }

    double Order::GetTotal() const
    {
        return m_total;
    }

    OrderStatus Order::GetStatus() const
    {
        return m_status;
    }

    const std::vector<OrderItem>& Order::GetItems() const
    {
        return m_items;
    }

    void Order::MarkPaid()
    {
        if (m_status != OrderStatus::PendingPayment)
            throw GameStoreException("Заказ не ожидает оплаты.");

        m_status = OrderStatus::Paid;
    }

    bool Order::Cancel()
    {
        if (m_status == OrderStatus::Cancelled)
            return false;

        if (m_status == OrderStatus::Paid)
            throw GameStoreException("Оплаченный заказ нельзя отменить.");

        m_status = OrderStatus::Cancelled;

        return true;
    }
}