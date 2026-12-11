using System;

namespace game_store
{
    public class GamePrice : IEquatable<GamePrice>
    {
        private double amount;

        public double Amount => amount;

        public GamePrice(double amount = 0.0)
        {
            if (amount < 0.0)
            {
                throw new ArgumentException("Цена не может быть отрицательной.");
            }

            this.amount = amount;
        }

        public static GamePrice operator +(GamePrice first, GamePrice second)
        {
            if (first is null || second is null)
            {
                throw new ArgumentNullException("Суммы не могут быть null.");
            }

            return new GamePrice(first.amount + second.amount);
        }

        public bool Equals(GamePrice other)
        {
            if (other is null)
            {
                return false;
            }

            return amount == other.amount;
        }

        public override bool Equals(object obj)
        {
            return obj is GamePrice other && Equals(other);
        }

        public override int GetHashCode()
        {
            return amount.GetHashCode();
        }

        public static bool operator ==(GamePrice first, GamePrice second)
        {
            if (ReferenceEquals(first, second))
            {
                return true;
            }

            if (first is null || second is null)
            {
                return false;
            }

            return first.Equals(second);
        }

        public static bool operator !=(GamePrice first, GamePrice second)
        {
            return !(first == second);
        }

        public override string ToString()
        {
            return $"{amount:F2} руб.";
        }
    }
}