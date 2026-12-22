#include "payment.hpp"

namespace game_store
{
    Payment::Payment(int orderId, double amount, PaymentStatus status) :
        m_orderId(orderId),
        m_amount(amount),
        m_status(status) {}

    int Payment::GetOrderId() const
    {
        return m_orderId;
    }

    double Payment::GetAmount() const
    {
        return m_amount;
    }

    PaymentStatus Payment::GetStatus() const
    {
        return m_status;
    }
}