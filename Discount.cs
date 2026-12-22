namespace GameStore;

public sealed class Discount(string name, decimal percent)
{
    public string Name { get; } = name;
    public decimal Percent { get; } = percent is >= 0 and <= 100 ? percent : throw new ArgumentOutOfRangeException(nameof(percent));

    public IPricePolicy CreatePolicy() => new DiscountPricePolicy(Percent);
}