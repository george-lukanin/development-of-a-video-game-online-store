#include "offlinevideogame.hpp"
#include "onlinevideogame.hpp"
#include "gamestoreexception.hpp"
#include "gamepricecalculator.hpp"
#include "pricepolicy.hpp"

#include <iostream>
#include <memory>
#include <exception>
#include <windows.h>

using namespace game_store;

void ProcessLending(ILendable& game)
{
    std::cout << "Работа через интерфейс ILendable:\n";

    game.Borrow();

    std::cout << "Статус выдачи: " << (game.IsBorrowed() ? "Выдана" : "Не выдана") << '\n';

    game.Return();
}

void TryLending(BaseVideoGame& game)
{
    ILendable* lendable = dynamic_cast<ILendable*>(&game);

    if (lendable != nullptr)
    {
        std::cout << "Объект поддерживает ILendable.\n";

        ProcessLending(*lendable);
    }

    else
    {
        std::cout << "Объект нельзя выдать напрокат.\n";
    }
}

int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    std::cout << "===== Создание объектов =====\n";

    OfflineVideoGame game1("Half-Life 2", "FPS", 399.0);

    OnlineVideoGame game2("Team Fortress 2", "FPS", 0.0);

    std::cout << "\n===== Работа через базовый класс =====\n";

    BaseVideoGame* games[] =
    {
        &game1,
        &game2
    };

    for (const BaseVideoGame* game : games)
    {
        game->PrintInfo();
        std::cout << '\n';
    }

    std::cout << "\n===== Работа через интерфейс ILendable =====\n";

    ILendable* lendableGames[] =
    {
        &game1,
        &game2
    };

    for (ILendable* game : lendableGames)
    {
        ProcessLending(*game);

        std::cout << '\n';
    }

    std::cout << "\n===== Множественное наследование =====\n";

    BaseVideoGame& baseReference = game1;

    ILendable& interfaceReference = game1;

    baseReference.PrintInfo();

    interfaceReference.Borrow();

    interfaceReference.Return();

    std::cout << "\n===== Раннее и позднее связывание =====\n";

    BaseVideoGame& reference = game1;

    std::cout << "Вызов виртуального метода Describe():\n";

    reference.Describe();

    std::cout << "Вызов невиртуального метода ShowType():\n";

    reference.ShowType();

    std::cout << "Вызов ShowType() непосредственно у объекта:\n";

    game1.ShowType();

    std::cout << "\n===== Проверка типа dynamic_cast =====\n";

    TryLending(game1);

    std::cout << '\n';

    TryLending(game2);

    std::cout << "\n===== Конфигурирование поведения =====\n";

    GamePriceCalculator calculator(std::make_unique<RegularPricePolicy>());

    std::cout << "Обычная цена: " << calculator.Calculate(game1.GetPrice()) << '\n';

    calculator.SetPolicy(std::make_unique<DiscountPricePolicy>(20.0));

    std::cout << "Цена со скидкой 20%: " << calculator.Calculate(game1.GetPrice()) << '\n';

    calculator.SetPolicy(std::make_unique<DiscountPricePolicy>(50.0));

    std::cout << "Цена со скидкой 50%: " << calculator.Calculate(game1.GetPrice()) << '\n';

    std::cout << "\n===== Проверка исключений =====\n";

    try
    {
        std::cout << "Попытка выдать игру напрокат:\n";

        game1.Borrow();

        std::cout << "Попытка повторно выдать ту же игру:\n";

        game1.Borrow();
    }

    catch (const GameStoreException& exception)
    {
        std::cout << "Ошибка магазина: " << exception.what() << '\n';
    }

    catch (const std::exception& exception)
    {
        std::cout << "Стандартная ошибка: " << exception.what() << '\n';
    }

    std::cout << "\n===== Проверка возврата игры =====\n";

    try
    {
        game1.Return();

        game1.Return();
    }

    catch (const GameStoreException& exception)
    {
        std::cout << "Ошибка магазина: " << exception.what() << '\n';
    }

    std::cout << "\n===== Проверка отрицательной цены =====\n";

    try
    {
        game1.ChangePrice(-100.0);
    }

    catch (const GameStoreException& exception)
    {
        std::cout << "Ошибка изменения цены: " << exception.what() << '\n';
    }

    std::cout << "\n===== Конец программы =====\n";

    return 0;
}
