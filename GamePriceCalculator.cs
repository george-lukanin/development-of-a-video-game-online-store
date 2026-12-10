using System;

namespace game_store
{
    public class GamePriceCalculator
    {
        private IPricePolicy policy;

        public GamePriceCalculator(IPricePolicy policy)
        {
            this.policy = policy ?? throw new ArgumentNullException(nameof(policy));
        }

        public void SetPolicy(IPricePolicy policy)
        {
            if (policy == null)
            {
                throw new ArgumentNullException(nameof(policy));
            }

            this.policy = policy;
        }

        public double Calculate(double price)
        {
            return policy.CalculatePrice(price);
        }
    }
}