namespace GameStore;

public abstract class BaseVideoGame
{
    private IPricePolicy _pricePolicy = new RegularPricePolicy();

    protected BaseVideoGame(int id, string title, Genre genre, decimal price, string description)
    {
        if (price < 0)
            throw new GameStoreException("Цена не может быть отрицательной.");

        Id = id;
        Title = title;
        Genre = genre;
        Price = price;
        Description = description;
    }

    public int Id { get; }

    public string Title { get; }

    public Genre Genre { get; }

    public decimal Price { get; private set; }

    public string Description { get; }

    public bool IsAvailableForSale { get; private set; } = true;

    public decimal GetEffectivePrice() => _pricePolicy.CalculatePrice(Price);

    public void SetDiscount(Discount? discount) => _pricePolicy = discount?.CreatePolicy() ?? new RegularPricePolicy();

    public void ChangePrice(decimal price)
    {
        if (price < 0)
            throw new GameStoreException("Цена не может быть отрицательной.");

        Price = price;
    }

    public void SetAvailability(bool available) => IsAvailableForSale = available;

    public abstract string GetPlatform();

    public override string ToString() => $"{Title} | {Genre} | {GetPlatform()} | {GetEffectivePrice()}";
}