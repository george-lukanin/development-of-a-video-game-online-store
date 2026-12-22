namespace GameStore;

public sealed class OrderItem(BaseVideoGame game, decimal price)
{
    public int GameId { get; } = game.Id;

    public string GameTitle { get; } = game.Title;

    public decimal Price { get; } = price;
}