namespace GameStore;

public sealed class DiscountPricePolicy(decimal percent) : IPricePolicy
{
    private readonly decimal _percent = percent is >= 0 and <= 100 ? percent : throw new ArgumentOutOfRangeException(nameof(percent), "Скидка должна быть от 0 до 100%.");

    public decimal CalculatePrice(decimal price) => decimal.Round(price * (1 - _percent / 100), 2);
}