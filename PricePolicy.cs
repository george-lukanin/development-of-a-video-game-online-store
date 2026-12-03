using System;

namespace game_store
{
    public class RegularPricePolicy : IPricePolicy
    {
        public double CalculatePrice(double price)
        {
            return price;
        }
    }

    public class DiscountPricePolicy : IPricePolicy
    {
        private double discount;

        public DiscountPricePolicy(double discount)
        {
            if (discount < 0 || discount > 100)
            {
                throw new ArgumentException("Скидка должна быть от 0 до 100 процентов.");
            }

            this.discount = discount;
        }

        public double CalculatePrice(double price)
        {
            return price * (1.0 - discount / 100.0);
        }
    }
}