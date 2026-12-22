#include "buyer.hpp"
#include "catalog.hpp"
#include "gamestoreexception.hpp"
#include "offlinevideogame.hpp"
#include "onlinevideogame.hpp"
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <windows.h>

using namespace game_store;

static int ReadInt()
{
    int value;

    if (!(std::cin >> value))
    {
        std::cin.clear();

        std::cin.ignore(10000, '\n');

        throw GameStoreException("Введите целое число.");
    }

    return value;
}

static void ShowCatalog(const Catalog& catalog)
{
    std::cout << "\n=== Каталог ===\n";

    for (const auto& game : catalog.GetGames())
        std::cout << game->GetId() << ". " << game->GetTitle() << " | " << game->GetGenre().GetName() << " | " << game->GetPlatform() << " | " << std::fixed << std::setprecision(2) << game->GetEffectivePrice() << '\n';
}

static void ShowOrders(const Buyer& buyer)
{
    if (buyer.GetOrders().empty())
    {
        std::cout << "Заказов пока нет.\n";

        return;
    }

    for (const auto& order : buyer.GetOrders())
    {
        const char* status = order.GetStatus() == OrderStatus::Paid ? "PAID" : order.GetStatus() == OrderStatus::Cancelled ? "CANCELLED" : "PENDING_PAYMENT";

        std::cout << "Заказ #" << order.GetId() << " | " << status << " | сумма " << order.GetTotal() << '\n';
    }
}

int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    Catalog catalog;

    catalog.Add(std::make_shared<OfflineVideoGame>(1, "Hollow Knight", Genre("Метроидвания"), 599, "Приключение."));

    catalog.Add(std::make_shared<OnlineVideoGame>(2, "Deep Rock Galactic", Genre("Кооператив"), 899, "Онлайн-игра."));

    catalog.Add(std::make_shared<OnlineVideoGame>(3, "Stardew Valley", Genre("Симулятор"), 499, "Ферма и приключения."));

    Buyer buyer(1, "Покупатель");

    while (true)
    {
        std::cout << "=== GAME STORE ===\n"
            << "1. Показать каталог\n"
            << "2. Найти игру\n"
            << "3. Добавить игру в корзину\n"
            << "4. Удалить игру из корзины\n"
            << "5. Показать корзину\n"
            << "6. Оформить заказ\n"
            << "7. Оплатить / повторить оплату\n"
            << "8. Отменить заказ\n"
            << "9. Показать заказы\n"
            << "10. Показать библиотеку\n"
            << "0. Выход\n"
            << "Выберите действие: ";

        try
        {
            const int choice = ReadInt();

            if (choice == 0)
                break;

            if (choice == 1)
            {
                ShowCatalog(catalog);
            }

            else if (choice == 2)
            {
                std::cout << "Введите слово для поиска: ";

                std::string query;

                std::cin >> query;

                for (const auto& game : catalog.Search(query))
                    std::cout << game->GetId() << ". " << game->GetTitle() << " — " << game->GetEffectivePrice() << '\n';
            }

            else if (choice == 3)
            {
                ShowCatalog(catalog);

                std::cout << "ID игры: ";

                auto game = catalog.FindById(ReadInt());

                if (!game) throw GameStoreException("Игра не найдена.");

                buyer.AddGameToCart(game);

                std::cout << "Игра добавлена.\n";
            }

            else if (choice == 4)
            {
                std::cout << "ID игры: ";

                buyer.RemoveGameFromCart(ReadInt());

                std::cout << "Игра удалена.\n";
            }

            else if (choice == 5)
            {
                const auto& items = buyer.GetCart().GetItems();

                if (items.empty()) std::cout << "Корзина пуста.\n";

                for (const auto& game : items)
                    std::cout << game->GetId() << ". " << game->GetTitle() << " — " << game->GetEffectivePrice() << '\n';
                
                std::cout << "Итого: " << buyer.GetCart().CalculateTotal() << '\n';
            }

            else if (choice == 6)
            {
                auto& order = buyer.Checkout();

                std::cout << "Создан заказ #" << order.GetId() << ", сумма " << order.GetTotal() << '\n';
            }

            else if (choice == 7)
            {
                ShowOrders(buyer);

                std::cout << "ID заказа: ";

                const int id = ReadInt();

                std::cout << "Платёж успешен? (1 — да, 0 — отказ): ";

                const bool accepted = ReadInt() == 1;

                const auto payment = buyer.Pay(id, accepted);

                std::cout << "Результат: " << (payment.GetStatus() == PaymentStatus::Success ? "SUCCESS" : "REJECTED") << '\n';
            }

            else if (choice == 8)
            {
                ShowOrders(buyer);

                std::cout << "ID заказа: ";

                std::cout << (buyer.CancelOrder(ReadInt()) ? "Заказ отменён.\n" : "Заказ уже был отменён.\n");
            }

            else if (choice == 9)
            {
                ShowOrders(buyer);
            }

            else if (choice == 10)
            {
                const auto& licenses = buyer.GetLibrary().GetLicenses();
                
                if (licenses.empty())
                    std::cout << "Библиотека пока пуста.\n";

                for (const auto& license : licenses)
                {
                    auto game = catalog.FindById(license.GetGameId());
                   
                    std::cout << (game ? game->GetTitle() : "Игра") << " | заказ #" << license.GetOrderId() << '\n';
                }
            }

            else
            {
                std::cout << "Неизвестная команда.\n";
            }
        }

        catch (const std::exception& ex)
        {
            std::cout << "Ошибка: " << ex.what() << '\n';
        }
    }

    return 0;
}