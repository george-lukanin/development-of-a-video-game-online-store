using System;
using System.Collections.Generic;
using System.Linq;

namespace game_store
{
    internal class Program
    {
        abstract record Payment;

        sealed record CashPayment(double Amount) : Payment;

        sealed record CardPayment(
            double Amount,
            string CardNumber) : Payment;

        sealed record BonusPayment(int Points) : Payment;

        class GameStoreDemo
        {
            private double discount = 20.0;

            public void PrintDiscountedPrice(double price)
            {
                Func<double, double> calculate =
                    originalPrice =>
                        originalPrice * (1.0 - discount / 100.0);

                Console.WriteLine(
                    $"Цена со скидкой через захват переменной: {calculate(price):F2}");
            }
        }

        class GamePromotion
        {
            private Func<double, double> calculatePrice;

            public GamePromotion(Func<double, double> behavior)
            {
                calculatePrice = behavior;
            }

            public double Calculate(double price)
            {
                return calculatePrice(price);
            }

            public void SetBehavior(Func<double, double> behavior)
            {
                calculatePrice = behavior;
            }
        }

        static void PrintContainer<T>(IEnumerable<T> container)
        {
            Console.WriteLine("Содержимое контейнера:");

            foreach (T item in container)
            {
                Console.WriteLine(item);
            }
        }

        static void Main()
        {
            Console.WriteLine("===== Создание массива =====");

            BaseVideoGame[] initialGames =
            {
                new OfflineVideoGame("Half-Life 2", "FPS", 399.0),
                new OnlineVideoGame("Team Fortress 2", "FPS", 0.0),
                new OfflineVideoGame("Minecraft", "Sandbox", 999.0),
                new OnlineVideoGame("Counter-Strike 2", "Shooter", 0.0)
            };

            Console.WriteLine($"Количество игр в массиве: {initialGames.Length}");
            
            Console.WriteLine("\n===== List =====");

            List<BaseVideoGame> games = initialGames.ToList();

            Console.WriteLine($"Количество игр в List: {games.Count}");

            Console.WriteLine("\nСодержимое коллекции:");

            games.ForEach(game => game.PrintInfo());

            Console.WriteLine("\n===== LinkedList =====");

            LinkedList<string> operationHistory = new LinkedList<string>();

            operationHistory.AddLast("Создание игры");
            operationHistory.AddLast("Добавление в каталог");
            operationHistory.AddLast("Изменение цены");
            operationHistory.AddLast("Проверка наличия");

            foreach (string operation in operationHistory)
            {
                Console.WriteLine(operation);
            }

            Console.WriteLine("\n===== SortedDictionary =====");

            SortedDictionary<string, double> gameCatalog = new SortedDictionary<string, double>();

            games.ForEach(game => gameCatalog[game.Title] = game.Price);

            foreach (var item in gameCatalog)
            {
                Console.WriteLine($"{item.Key} - {item.Value}");
            }

            Console.WriteLine($"Поиск Minecraft: {gameCatalog.ContainsKey("Minecraft")}");

            Console.WriteLine("\n===== Span =====");

            BaseVideoGame[] spanSource = games.ToArray();

            Span<BaseVideoGame> gameSpan = spanSource.AsSpan();

            Console.WriteLine($"Количество элементов в Span: {gameSpan.Length}");

            foreach (BaseVideoGame game in gameSpan)
            {
                Console.WriteLine(game.Title);
            }

            Console.WriteLine("\n===== MinBy и MaxBy =====");

            BaseVideoGame cheapestGame = games.MinBy(game => game.Price);

            BaseVideoGame mostExpensiveGame = games.MaxBy(game => game.Price);

            Console.WriteLine($"Самая дешёвая игра: {cheapestGame.Title} - {cheapestGame.Price}");

            Console.WriteLine($"Самая дорогая игра: {mostExpensiveGame.Title} - {mostExpensiveGame.Price}");

            Console.WriteLine("\n===== FindIndex и Contains =====");

            List<string> genres = new List<string>
            {
                "FPS", "Sandbox", "RPG", "Strategy"
            };

            int genreIndex = genres.FindIndex(genre => genre == "Sandbox");

            Console.WriteLine($"Индекс жанра Sandbox: {genreIndex}");

            Console.WriteLine($"Содержится ли RPG: {genres.Contains("RPG")}");

            Console.WriteLine("\n===== Find =====");

            BaseVideoGame foundGame = games.Find(game => game.Price > 500.0);

            if (foundGame != null)
            {
                Console.WriteLine($"Первая игра дороже 500: {foundGame.Title}");
            }

            Console.WriteLine("\n===== Where =====");

            List<string> expensiveGames = games.Where(game => game.Price >= 500.0).Select(game => game.Title).ToList();

            Console.WriteLine("Игры стоимостью от 500:");

            expensiveGames.ForEach(title => Console.WriteLine(title));

            Console.WriteLine("\n===== Remove =====");

            genres.Remove("RPG");

            Console.WriteLine("Жанры после удаления RPG:");

            genres.ForEach(genre => Console.WriteLine(genre));

            games.RemoveAll(game => game.Price == 0.0);

            Console.WriteLine("Игры после удаления бесплатных:");

            games.ForEach(game => Console.WriteLine($"{game.Title} - {game.Price}"));

            Console.WriteLine("\n===== Sort =====");

            games.Sort((first, second) => first.Price.CompareTo(second.Price));

            Console.WriteLine("Игры после сортировки:");

            games.ForEach(game => Console.WriteLine($"{game.Title} - {game.Price}"));

            Console.WriteLine("\n===== Where =====");

            var availableGames = games.Where(game => game.Price >= 300.0);

            foreach (BaseVideoGame game in availableGames)
            {
                Console.WriteLine($"Игра дороже 300: {game.Title}");
            }

            Console.WriteLine("\n===== Select =====");

            List<double> discountedPrices = games.Select(game => game.Price * 0.9).ToList();

            discountedPrices.ForEach(price => Console.WriteLine(price));

            var gameTitles = games.Select(game => game.Title);

            foreach (string title in gameTitles)
            {
                Console.WriteLine($"Название: {title}");
            }

            Console.WriteLine("\n===== Any =====");

            bool hasExpensiveGame = games.Any(game => game.Price > 900.0);

            Console.WriteLine($"Есть игра дороже 900: {(hasExpensiveGame ? "Да" : "Нет")}");

            Console.WriteLine("\n===== Record и switch =====");

            List<Payment> payments = new List<Payment>
            {
                new CashPayment(500.0),
                new CardPayment(700.0, "1234"),
                new BonusPayment(250)
            };

            foreach (Payment payment in payments)
            {
                switch (payment)
                {
                    case CashPayment cash:
                        Console.WriteLine($"Оплата наличными: {cash.Amount}");
                        break;

                    case CardPayment card:
                        Console.WriteLine($"Оплата картой: {card.Amount}, карта: {card.CardNumber}");
                        break;

                    case BonusPayment bonus:
                        Console.WriteLine($"Оплата бонусами: {bonus.Points} баллов");
                        break;
                }
            }

            Console.WriteLine("\n===== Захват переменной =====");

            double discount = 10.0;

            Func<double> captureVariable = () => discount;

            Console.WriteLine($"Исходная скидка: {discount}");

            discount = 25.0;

            Console.WriteLine($"После изменения скидки: {discount}");

            Console.WriteLine($"Значение внутри лямбды: {captureVariable()}");

            GameStoreDemo store = new GameStoreDemo();

            store.PrintDiscountedPrice(1000.0);

            Console.WriteLine("\n===== Func =====");

            GamePromotion promotion = new GamePromotion(price => price * 0.8);

            Console.WriteLine($"Первое поведение (скидка 20%): {promotion.Calculate(1000.0)}");

            promotion.SetBehavior(price => price * 0.5);

            Console.WriteLine($"Новое поведение (скидка 50%): {promotion.Calculate(1000.0)}");

            Console.WriteLine("\n===== Обобщенный метод =====");

            List<int> numbers = new List<int>
            {
                10, 20, 30
            };

            List<string> names = new List<string>
            {
                "Minecraft",
                "Half-Life 2",
                "Counter-Strike 2"
            };

            PrintContainer(numbers);

            PrintContainer(names);

            Console.WriteLine("\n===== Конец программы =====");
        }
    }
}