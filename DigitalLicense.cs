namespace GameStore;

public sealed class DigitalLicense(int buyerId, int gameId, int orderId)
{
    public int BuyerId { get; } = buyerId;

    public int GameId { get; } = gameId;

    public int OrderId { get; } = orderId;

    public DateTime CreatedAt { get; } = DateTime.Now;
}