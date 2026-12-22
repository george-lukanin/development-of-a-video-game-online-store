using System;
using System.Numerics;

namespace game_store
{
    public static class GameCalculations
    {
        public static T CalculateAverage<T>(T[] values)
            where T : INumber<T>
        {
            if (values == null)
            {
                throw new ArgumentNullException(nameof(values));
            }

            if (values.Length == 0)
            {
                return T.Zero;
            }

            T sum = T.Zero;

            foreach (T value in values)
            {
                sum += value;
            }

            return sum / T.CreateChecked(values.Length);
        }
    }
}