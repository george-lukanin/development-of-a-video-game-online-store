using System;
using System.Collections.Generic;

namespace game_store
{
    internal class Program
    {
        static void ProcessLending(ILendable game)
        {
            Console.WriteLine("Работа через интерфейс ILendable:");

            game.Borrow();

            Console.WriteLine($"Статус выдачи: {(game.IsBorrowed ? "Выдана" : "Не выдана")}");

            game.Return();
        }

        static void TryLending(BaseVideoGame game)
        {
            Console.WriteLine("Проверка через is:");

            if (game is ILendable)
            {
                Console.WriteLine("Объект реализует интерфейс ILendable.");
            }

            else
            {
                Console.WriteLine("Объект не реализует ILendable.");
            }

            Console.WriteLine("Проверка через as:");

            ILendable lendable = game as ILendable;

            if (lendable != null)
            {
                Console.WriteLine("Объект можно выдать напрокат.");

                ProcessLending(lendable);
            }

            else
            {
                Console.WriteLine("Объект нельзя выдать напрокат.");
            }
        }

        static void Main()
        {
            Console.WriteLine("===== Создание объектов =====");

            OfflineVideoGame game1 = new OfflineVideoGame("Half-Life 2", "FPS", 399.0);

            OnlineVideoGame game2 = new OnlineVideoGame("Team Fortress 2", "FPS", 0.0);

            Console.WriteLine("\n===== Работа через базовый класс =====");

            List<BaseVideoGame> games = new List<BaseVideoGame> { game1, game2 };

            foreach (BaseVideoGame game in games)
            {
                game.PrintInfo();

                Console.WriteLine();
            }

            Console.WriteLine("\n===== Работа через интерфейс ILendable =====");

            List<ILendable> lendableGames = new List<ILendable> { game1, game2 };

            foreach (ILendable game in lendableGames)
            {
                ProcessLending(game);

                Console.WriteLine();
            }

            Console.WriteLine("\n===== Множественное наследование =====");

            BaseVideoGame baseReference = game1;

            ILendable interfaceReference = game1;

            baseReference.PrintInfo();

            interfaceReference.Borrow();

            interfaceReference.Return();

            Console.WriteLine("\n===== Раннее и позднее связывание =====");

            BaseVideoGame reference = game1;

            Console.WriteLine("Вызов виртуального метода Describe():");

            reference.Describe();

            Console.WriteLine("Вызов метода ShowType() через базовый класс:");

            reference.ShowType();

            Console.WriteLine("Вызов ShowType() через производный класс:");

            game1.ShowType();

            Console.WriteLine("\n===== Проверка типа is и as =====");

            TryLending(game1);

            Console.WriteLine();

            TryLending(game2);

            Console.WriteLine("\n===== Конфигурирование поведения =====");

            GamePriceCalculator calculator = new GamePriceCalculator(new RegularPricePolicy());

            Console.WriteLine($"Обычная цена: {calculator.Calculate(game1.Price):F2}");

            calculator.SetPolicy(new DiscountPricePolicy(20.0));

            Console.WriteLine($"Цена со скидкой 20%: {calculator.Calculate(game1.Price):F2}");

            calculator.SetPolicy(new DiscountPricePolicy(50.0));

            Console.WriteLine($"Цена со скидкой 50%: {calculator.Calculate(game1.Price):F2}");

            Console.WriteLine("\n===== Сортировка через IComparable =====");

            List<BaseVideoGame> sortedGames = new List<BaseVideoGame>{game1, game2, new OfflineVideoGame("Minecraft", "Sandbox", 999.0)};

            sortedGames.Sort();

            Console.WriteLine("Игры в алфавитном порядке:");

            foreach (BaseVideoGame game in sortedGames)
            {
                Console.WriteLine(game.Title);
            }

            Console.WriteLine("\n===== Проверка исключений =====");

            try
            {
                Console.WriteLine("Попытка выдать игру напрокат:");

                game1.Borrow();

                Console.WriteLine("Попытка повторно выдать ту же игру:");

                game1.Borrow();
            }

            catch (GameStoreException exception)
            {
                Console.WriteLine($"Ошибка магазина: {exception.Message}");
            }

            catch (ArgumentException exception)
            {
                Console.WriteLine($"Ошибка аргумента: {exception.Message}");
            }

            Console.WriteLine("\n===== Проверка возврата игры =====");

            try
            {
                game1.Return();

                game1.Return();
            }

            catch (GameStoreException exception)
            {
                Console.WriteLine($"Ошибка магазина: {exception.Message}");
            }

            Console.WriteLine("\n===== Проверка отрицательной цены =====");

            try
            {
                game1.ChangePrice(-100.0);
            }

            catch (GameStoreException exception)
            {
                Console.WriteLine( $"Ошибка изменения цены: {exception.Message}");
            }

            Console.WriteLine("\n===== Проверка finally после успеха =====");

            try
            {
                Console.WriteLine("Начало выполнения операции.");
            }

            catch (GameStoreException exception)
            {
                Console.WriteLine($"Перехвачено исключение: {exception.Message}");
            }

            finally
            {
                Console.WriteLine("Блок finally: операция завершена.");
            }

            Console.WriteLine("\n===== Проверка finally после исключения =====");

            try
            {
                Console.WriteLine("Начало выполнения операции.");

                throw new GameStoreException("Демонстрационное исключение.");
            }

            catch (GameStoreException exception)
            {
                Console.WriteLine($"Перехвачено исключение: {exception.Message}");
            }

            finally
            {
                Console.WriteLine("Блок finally: операция завершена.");
            }

            Console.WriteLine("\n===== Конец программы =====");
        }
    }
}