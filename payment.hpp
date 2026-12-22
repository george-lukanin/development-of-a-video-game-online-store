#pragma once

namespace game_store
{
    enum class PaymentStatus
    {
        Success,
        Rejected,
        TechnicalError
    };

    class Payment
    {
        int m_orderId;

        double m_amount;

        PaymentStatus m_status;

    public:
        Payment(int orderId, double amount, PaymentStatus status);

        int GetOrderId() const;

        double GetAmount() const;

        PaymentStatus GetStatus() const;
    };
}