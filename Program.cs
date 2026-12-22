using GameStore;

var catalog = new Catalog();

catalog.Add(new OfflineVideoGame(1, "Hollow Knight", new Genre("Метроидвания"), 599, "Приключение в подземном мире."));

catalog.Add(new OnlineVideoGame(2, "Deep Rock Galactic", new Genre("Кооператив"), 899, "Командная онлайн-игра."));

catalog.Add(new OnlineVideoGame(3, "Stardew Valley", new Genre("Симулятор"), 499, "Ферма, исследование и приключения."));

var buyer = new Buyer(1, "Покупатель");

while (true)
{
    Console.WriteLine("""
    === GAME STORE ===
    1. Показать каталог
    2. Найти игру
    3. Добавить игру в корзину
    4. Удалить игру из корзины
    5. Показать корзину
    6. Оформить заказ
    7. Оплатить / повторить оплату
    8. Отменить заказ
    9. Показать заказы
    10. Показать библиотеку
    0. Выход
    """);

    Console.Write("Выберите действие: ");

    var choice = Console.ReadLine();

    try
    {
        switch (choice)
        {
            case "1":
                catalog.Print();

                break;

            case "2":
                Console.Write("Название или жанр: ");

                foreach (var game in catalog.Search(Console.ReadLine() ?? ""))
                    Console.WriteLine($"{game.Id}. {game}");

                break;

            case "3":
                catalog.Print();

                Console.Write("ID игры: ");

                buyer.AddGameToCart(catalog.FindById(ReadInt()) ?? throw new GameStoreException("Игра не найдена."));

                Console.WriteLine("Игра добавлена.");

                break;

            case "4":
                PrintCart(buyer.Cart);

                Console.Write("ID игры: ");

                buyer.RemoveGameFromCart(ReadInt());

                Console.WriteLine("Игра удалена.");

                break;

            case "5":
                PrintCart(buyer.Cart);

                break;

            case "6":
                var order = buyer.Checkout();

                Console.WriteLine($"Создан {order}");

                break;

            case "7":
                PrintOrders(buyer);

                Console.Write("ID заказа: ");

                var orderId = ReadInt();

                Console.Write("Платёж успешен? (д/н): ");

                var accepted = (Console.ReadLine() ?? "").Trim().Equals("д", StringComparison.OrdinalIgnoreCase);

                var payment = buyer.Pay(orderId, accepted);

                Console.WriteLine($"Результат оплаты: {payment.Status}");

                if (accepted)
                    Console.WriteLine("Лицензии добавлены в библиотеку.");

                else Console.WriteLine("Заказ ожидает оплаты — можно повторить попытку.");

                break;

            case "8":
                PrintOrders(buyer);

                Console.Write("ID заказа: ");

                var cancelled = buyer.CancelOrder(ReadInt());

                Console.WriteLine(cancelled ? "Заказ отменён." : "Заказ уже был отменён.");

                break;

            case "9":
                PrintOrders(buyer);

                break;

            case "10":
                Console.WriteLine("\n=== Библиотека ===");

                if (buyer.Library.Licenses.Count == 0)
                    Console.WriteLine("Пока нет приобретённых игр.");

                foreach (var license in buyer.Library.Licenses)
                {
                    var game = catalog.FindById(license.GameId);

                    Console.WriteLine($"{game?.Title ?? $"Игра #{license.GameId}"} " + $"(заказ #{license.OrderId})");
                }

                break;

            case "0":
                return;

            default:
                Console.WriteLine("Неизвестная команда.");

                break;
        }
    }

    catch (Exception ex) when (ex is GameStoreException or FormatException)
    {
        Console.WriteLine($"Ошибка: {ex.Message}");
    }
}

static int ReadInt()
{
    if (!int.TryParse(Console.ReadLine(), out var value))
        throw new FormatException("Введите целое число.");

    return value;
}

static void PrintCart(Cart cart)
{
    Console.WriteLine("\n=== Корзина ===");

    if (cart.Count == 0)
    {
        Console.WriteLine("Корзина пуста.");

        return;
    }

    foreach (var game in cart.Items)
        Console.WriteLine($"{game.Id}. {game.Title} — {game.GetEffectivePrice():C}");

    Console.WriteLine($"Итого: {cart.CalculateTotal()}");
}

static void PrintOrders(Buyer buyer)
{
    Console.WriteLine("\n=== Заказы ===");

    if (buyer.Orders.Count == 0) Console.WriteLine("Заказов пока нет.");

    foreach (var order in buyer.Orders)
        Console.WriteLine(order);
}