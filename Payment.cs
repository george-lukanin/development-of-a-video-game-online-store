namespace GameStore;

public enum PaymentStatus
{
    Success,
    Rejected,
    TechnicalError
}

public sealed class Payment(int orderId, decimal amount, PaymentStatus status)
{
    public int OrderId { get; } = orderId;

    public decimal Amount { get; } = amount;

    public PaymentStatus Status { get; } = status;

    public DateTime CreatedAt { get; } = DateTime.Now;
}