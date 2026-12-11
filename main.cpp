#include "offlinevideogame.hpp"
#include "onlinevideogame.hpp"
#include "gamestoreexception.hpp"
#include "gamepricecalculator.hpp"
#include "pricepolicy.hpp"
#include "gameprice.hpp"
#include "gamecalculations.hpp"
#include "gamecollection.hpp"

#include <iostream>
#include <memory>
#include <exception>
#include <windows.h>

using namespace game_store;

int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    std::cout << "===== Создание объектов =====\n";

    OfflineVideoGame game1("Half-Life 2", "FPS", 399.0);

    OnlineVideoGame game2("Team Fortress 2", "FPS", 0.0);

    std::cout << "\n===== Перегрузка методов =====\n";

    std::cout << "Поиск по названию Half-Life 2: " << (game1.Matches("Half-Life 2") ? "Найдена" : "Не найдена") << '\n';

    std::cout << "Поиск по цене 399: " << (game1.Matches(399.0) ? "Найдена" : "Не найдена") << '\n';

    std::cout << "\n===== Операторы сравнения =====\n";

    std::cout << "Сравнение game1 и game2 через ==: " << (game1 == game2 ? "Равны" : "Не равны") << '\n';

    std::cout << "Сравнение game1 и game2 через <: " << (game1 < game2 ? "game1 меньше game2" : "game1 не меньше game2") << '\n';

    std::cout << "\n===== Дружественный оператор вывода =====\n";

    std::cout << game1 << '\n';

    std::cout << game2 << '\n';

    std::cout << "\n===== Арифметические операторы =====\n";

    GamePrice price1(399.0);

    GamePrice price2(599.0);

    GamePrice totalPrice = price1 + price2;

    std::cout << "Сумма двух игр: " << totalPrice << '\n';

    price1 += price2;

    std::cout << "После применения +=: " << price1 << '\n';

    std::cout << "Сравнение денежных сумм: " << (price1 == totalPrice ? "Равны" : "Не равны") << '\n';

    std::cout << "\n===== Шаблонная функция =====\n";

    double gamePrices[] = { 399.0, 599.0, 799.0, 999.0 };

    std::cout << "Средняя стоимость игр: " << CalculateAverage(gamePrices) << '\n';

    double additionalPrices[] = { 100, 200, 300 };

    std::cout << "Средняя стоимость игр: " << CalculateAverage(additionalPrices) << '\n';

    std::cout << "\n===== Шаблонный класс =====\n";

    GameCollection<OfflineVideoGame, 5> offlineCollection;

    GameCollection<OnlineVideoGame, 5> onlineCollection;

    OfflineVideoGame game3("Minecraft", "Sandbox", 999.0);

    OnlineVideoGame game4("Counter-Strike 2", "Shooter", 0.0);

    offlineCollection.Add(game1);

    offlineCollection.Add(game3);

    onlineCollection.Add(game2);

    onlineCollection.Add(game4);

    std::cout << "Количество оффлайн-игр: " << offlineCollection.GetSize() << '\n';

    std::cout << "Количество онлайн-игр: " << onlineCollection.GetSize() << '\n';

    std::cout << "\n===== Шаблонный метод CountIf =====\n";

    std::size_t availableOfflineGames = offlineCollection.CountIf([](const OfflineVideoGame& game)
        {
            return !game.IsBorrowed();
        });

    std::size_t availableOnlineGames = onlineCollection.CountIf([](const OnlineVideoGame& game)
        {
            return !game.IsBorrowed();
        });

    std::cout << "Доступные оффлайн-игры: " << availableOfflineGames << '\n';

    std::cout << "Доступные онлайн-игры: " << availableOnlineGames << '\n';

    std::cout << "\n===== Выдача игр из коллекции =====\n";

    offlineCollection.BorrowAll();

    onlineCollection.BorrowAll();

    std::cout << "\n===== Возврат игр из коллекции =====\n";

    offlineCollection.ReturnAll();

    onlineCollection.ReturnAll();

    std::cout << "\n===== Конец программы =====\n";

    return 0;
}