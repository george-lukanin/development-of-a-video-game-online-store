namespace game_store
{
    public interface IPricePolicy
    {
        double CalculatePrice(double price);
    }
}