using System;

namespace game_store
{
    public class GameCollection<T>
        where T : ILendable
    {
        private T[] games;

        private int size;

        public GameCollection(int capacity)
        {
            if (capacity <= 0)
            {
                throw new ArgumentException("Размер коллекции должен быть положительным.");
            }

            games = new T[capacity];

            size = 0;
        }

        public void Add(T game)
        {
            if (game == null)
            {
                throw new ArgumentNullException(nameof(game));
            }

            if (size >= games.Length)
            {
                throw new InvalidOperationException("Коллекция игр заполнена.");
            }

            games[size] = game;

            size++;
        }

        public void BorrowAll()
        {
            for (int i = 0; i < size; i++)
            {
                if (!games[i].IsBorrowed)
                {
                    games[i].Borrow();
                }
            }
        }

        public void ReturnAll()
        {
            for (int i = 0; i < size; i++)
            {
                if (games[i].IsBorrowed)
                {
                    games[i].Return();
                }
            }
        }

        public int GetSize()
        {
            return size;
        }

        public int CountIf<TValue>(Func<T, TValue> selector, TValue expectedValue)
            where TValue : IEquatable<TValue>
        {
            if (selector == null)
            {
                throw new ArgumentNullException(nameof(selector));
            }

            int count = 0;

            for (int i = 0; i < size; i++)
            {
                TValue selectedValue = selector(games[i]);

                if (selectedValue != null && selectedValue.Equals(expectedValue))
                {
                    count++;
                }
            }

            return count;
        }
    }
}