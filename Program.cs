using System;
using System.Collections.Generic;

namespace game_store
{
    internal class Program
    {
        static void Main()
        {
            Console.WriteLine("===== Создание объектов =====");

            OfflineVideoGame game1 = new OfflineVideoGame("Half-Life 2", "FPS", 399.0);

            OnlineVideoGame game2 = new OnlineVideoGame("Team Fortress 2", "FPS", 0.0);

            Console.WriteLine("\n===== Перегрузка методов =====");

            Console.WriteLine($"Поиск по названию Half-Life 2: {(game1.Matches("Half-Life 2") ? "Найдена" : "Не найдена")}");

            Console.WriteLine($"Поиск по цене 399: {(game1.Matches(399.0) ? "Найдена" : "Не найдена")}");

            Console.WriteLine("\n===== Операторы сравнения =====");

            Console.WriteLine($"game1 == game2: {game1 == game2}");

            Console.WriteLine($"game1 != game2: {game1 != game2}");

            Console.WriteLine($"Equals: {game1.Equals(game2)}");

            Console.WriteLine($"GetHashCode game1: {game1.GetHashCode()}");

            Console.WriteLine($"GetHashCode game2: {game2.GetHashCode()}");

            Console.WriteLine("\n===== Вывод через ToString =====");

            Console.WriteLine(game1.ToString());

            Console.WriteLine(game2.ToString());

            Console.WriteLine("\n===== Арифметические операторы =====");

            GamePrice price1 = new GamePrice(399.0);

            GamePrice price2 = new GamePrice(599.0);

            GamePrice totalPrice = price1 + price2;

            Console.WriteLine($"Сумма двух игр: {totalPrice}");

            price1 += price2;

            Console.WriteLine($"После применения +=: {price1}");

            Console.WriteLine($"Сравнение через ==: {price1 == totalPrice}");

            Console.WriteLine($"Сравнение через !=: {price1 != price2}");

            Console.WriteLine("\n===== Обобщенный метод INumber =====");

            double[] gamePrices = { 399.0, 599.0, 799.0, 999.0 };

            Console.WriteLine($"Средняя стоимость игр: {GameCalculations.CalculateAverage(gamePrices):F2}");

            int[] additionalPrices = { 100, 200, 300 };

            Console.WriteLine($"Средняя стоимость игр: {GameCalculations.CalculateAverage(additionalPrices)}");

            Console.WriteLine("\n===== Обобщенный класс =====");

            GameCollection<OfflineVideoGame> offlineCollection = new GameCollection<OfflineVideoGame>(5);

            GameCollection<OnlineVideoGame> onlineCollection = new GameCollection<OnlineVideoGame>(5);

            OfflineVideoGame game3 = new OfflineVideoGame("Minecraft", "Sandbox", 999.0);

            OnlineVideoGame game4 = new OnlineVideoGame("Counter-Strike 2", "Shooter", 0.0);

            offlineCollection.Add(game1);

            offlineCollection.Add(game3);

            onlineCollection.Add(game2);

            onlineCollection.Add(game4);

            Console.WriteLine($"Количество оффлайн-игр: {offlineCollection.GetSize()}");

            Console.WriteLine($"Количество онлайн-игр: {onlineCollection.GetSize()}");

            Console.WriteLine("\n===== Обобщенный метод CountIf =====");

            int availableOfflineGames = offlineCollection.CountIf(game => game.IsBorrowed ? "Borrowed" : "Available", "Available");

            int availableOnlineGames = onlineCollection.CountIf(game => game.IsBorrowed ? "Borrowed" : "Available", "Available");

            Console.WriteLine($"Доступные оффлайн-игры: {availableOfflineGames}");

            Console.WriteLine($"Доступные онлайн-игры: {availableOnlineGames}");

            Console.WriteLine("\n===== Выдача игр из коллекций =====");

            offlineCollection.BorrowAll();

            onlineCollection.BorrowAll();

            Console.WriteLine("\n===== Возврат игр из коллекций =====");

            offlineCollection.ReturnAll();

            onlineCollection.ReturnAll();

            Console.WriteLine("\n===== Доступ в пределах сборки =====");

            Console.WriteLine($"Описание через internal: {game1.GetInternalDescription()}");

            Console.WriteLine("\n===== Конец программы =====");
        }
    }
}