#include "buyer.hpp"
#include "digitallicense.hpp"
#include "gamestoreexception.hpp"
#include <algorithm>
#include <utility>

namespace game_store
{
    Buyer::Buyer(int id, std::string name) : 
        m_id(id),
        m_name(std::move(name)) {}

    int Buyer::GetId() const
    {
        return m_id;
    }

    const std::string& Buyer::GetName() const
    {
        return m_name;
    }

    Cart& Buyer::GetCart()
    {
        return m_cart;
    }

    const Library& Buyer::GetLibrary() const
    {
        return m_library;
    }

    const std::vector<Order>& Buyer::GetOrders() const
    {
        return m_orders;
    }

    void Buyer::AddGameToCart(std::shared_ptr<BaseVideoGame> game)
    {
        m_cart.AddGame(std::move(game));
    }

    void Buyer::RemoveGameFromCart(int gameId)
    {
        m_cart.RemoveGame(gameId);
    }

    Order& Buyer::Checkout()
    {
        std::vector<OrderItem> items;

        for (const auto& game : m_cart.GetItems())
        {
            if (!game->IsAvailableForSale())
                throw GameStoreException("В корзине есть недоступная игра.");

            items.emplace_back(game->GetId(), game->GetTitle(), game->GetEffectivePrice());
        }

        m_orders.emplace_back(m_id, items);

        m_cart.Clear();

        return m_orders.back();
    }

    Order& Buyer::GetOrder(int orderId)
    {
        auto it = std::find_if(m_orders.begin(), m_orders.end(), [&](const auto& order) { return order.GetId() == orderId; });
        
        if (it == m_orders.end())
            throw GameStoreException("Заказ не найден.");

        return *it;
    }

    Payment Buyer::Pay(int orderId, bool accepted)
    {
        auto& order = GetOrder(orderId);

        if (order.GetStatus() == OrderStatus::Cancelled)
            throw GameStoreException("Отменённый заказ оплачивать нельзя.");

        if (order.GetStatus() == OrderStatus::Paid)
        {
            for (const auto& payment : m_payments)
                if (payment.GetOrderId() == orderId && payment.GetStatus() == PaymentStatus::Success)
                    return payment;

            throw GameStoreException("Заказ уже оплачен.");
        }

        Payment payment(orderId, order.GetTotal(), accepted ? PaymentStatus::Success : PaymentStatus::Rejected);

        m_payments.push_back(payment);

        if (accepted)
        {
            order.MarkPaid();
            
            for (const auto& item : order.GetItems())
                m_library.AddLicense(DigitalLicense(m_id, item.GetGameId(), orderId));
        }

        return payment;
    }

    bool Buyer::CancelOrder(int orderId) { return GetOrder(orderId).Cancel(); }
}