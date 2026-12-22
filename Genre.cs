namespace GameStore;

public sealed class Genre(string name)
{
    public string Name { get; } = string.IsNullOrWhiteSpace(name) ? "Без жанра" : name.Trim();

    public override string ToString() => Name;
}