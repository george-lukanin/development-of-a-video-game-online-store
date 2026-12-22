namespace GameStore;

public sealed class Catalog
{
    private readonly List<BaseVideoGame> _games = [];

    public IReadOnlyList<BaseVideoGame> Games => _games;

    public void Add(BaseVideoGame game)
    {
        ArgumentNullException.ThrowIfNull(game);

        if (_games.Any(existing => existing.Id == game.Id))
            throw new GameStoreException("Игра с таким ID уже есть в каталоге.");

        _games.Add(game);
    }

    public BaseVideoGame? FindById(int id) => _games.FirstOrDefault(game => game.Id == id);

    public IEnumerable<BaseVideoGame> Search(string text)
    {
        text ??= string.Empty;

        return _games.Where(game => game.Title.Contains(text, StringComparison.OrdinalIgnoreCase) || game.Genre.Name.Contains(text, StringComparison.OrdinalIgnoreCase));
    }

    public void Print()
    {
        Console.WriteLine("\n=== Каталог ===");

        if (_games.Count == 0)
        {
            Console.WriteLine("Каталог пока пуст.");

            return;
        }

        foreach (var game in _games)
        {
            Console.WriteLine($"{game.Id}. {game.Title} | {game.Genre} | " + $"{game.GetPlatform()} | {game.GetEffectivePrice()}");
        }
    }
}