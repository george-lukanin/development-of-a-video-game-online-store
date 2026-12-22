namespace GameStore;

public sealed class OnlineVideoGame(int id, string title, Genre genre, decimal price, string description) : BaseVideoGame(id, title, genre, price, description)
{
    public override string GetPlatform() => "Онлайн";
}