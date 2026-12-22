namespace GameStore;

public interface IPricePolicy
{
    decimal CalculatePrice(decimal price);
}