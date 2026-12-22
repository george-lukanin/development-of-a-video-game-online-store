namespace GameStore;

public sealed class Cart
{
    private const int MaxItems = 10;
    private readonly List<BaseVideoGame> _items = [];
    public IReadOnlyList<BaseVideoGame> Items => _items;
    public int Count => _items.Count;

    public void AddGame(BaseVideoGame game)
    {
        if (!game.IsAvailableForSale)
            throw new GameStoreException($"«{game.Title}» сейчас недоступна.");

        if (_items.Any(x => x.Id == game.Id))
            throw new GameStoreException("Эта игра уже находится в корзине.");

        if (_items.Count >= MaxItems)
            throw new GameStoreException("Достигнут лимит корзины.");

        _items.Add(game);
    }

    public void RemoveGame(int gameId)
    {
        var item = _items.FirstOrDefault(x => x.Id == gameId);

        if (item is null)
            throw new GameStoreException("Игры с таким ID нет в корзине.");

        _items.Remove(item);
    }

    public decimal CalculateTotal() => _items.Sum(x => x.GetEffectivePrice());

    public void Clear() => _items.Clear();
}