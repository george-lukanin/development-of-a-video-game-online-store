namespace GameStore;

public sealed class OfflineVideoGame(int id, string title, Genre genre, decimal price, string description) : BaseVideoGame(id, title, genre, price, description)
{
    public override string GetPlatform() => "־פפכאים";
}