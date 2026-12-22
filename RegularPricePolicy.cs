namespace GameStore;

public sealed class RegularPricePolicy : IPricePolicy
{
    public decimal CalculatePrice(decimal price) => price;
}