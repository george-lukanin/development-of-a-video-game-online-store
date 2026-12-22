#pragma once

#include "cart.hpp"
#include "library.hpp"
#include "order.hpp"
#include "payment.hpp"
#include <vector>

namespace game_store
{
    class Buyer
    {
        int m_id;

        std::string m_name;

        Cart m_cart;

        Library m_library;

        std::vector<Order> m_orders;

        std::vector<Payment> m_payments;

    public:
        Buyer(int id, std::string name);

        int GetId() const;

        const std::string& GetName() const;

        Cart& GetCart();

        const Library& GetLibrary() const;

        const std::vector<Order>& GetOrders() const;

        void AddGameToCart(std::shared_ptr<BaseVideoGame> game);

        void RemoveGameFromCart(int gameId);

        Order& Checkout();

        Payment Pay(int orderId, bool accepted);

        bool CancelOrder(int orderId);

        Order& GetOrder(int orderId);
    };
}