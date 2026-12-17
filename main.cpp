#include "offlinevideogame.hpp"
#include "onlinevideogame.hpp"
#include "gamestoreexception.hpp"
#include "gamepricecalculator.hpp"
#include "pricepolicy.hpp"
#include "gameprice.hpp"
#include "gamecalculations.hpp"

#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>
#include <windows.h>

using namespace game_store;

struct CashPayment
{
    double amount{};
};

struct CardPayment
{
    double amount{};
    std::string cardNumber{};
};

struct BonusPayment
{
    int points{};
};

class GameStoreDemo
{
private:
    double m_discount{ 20.0 };

public:
    void PrintDiscountedPrice(double price) const
    {
        auto calculate = [this](double originalPrice)
            {
                return originalPrice * (1.0 - m_discount / 100.0);
            };

        std::cout << "Цена со скидкой через [this]: " << calculate(price) << '\n';
    }
};

class GamePromotion
{
private:
    std::function<double(double)> m_calculatePrice{};

public:
    explicit GamePromotion(std::function<double(double)> behavior) : m_calculatePrice{ std::move(behavior) }
    {
    }

    double Calculate(double price) const
    {
        return m_calculatePrice(price);
    }

    void SetBehavior(std::function<double(double)> behavior)
    {
        m_calculatePrice = std::move(behavior);
    }
};

int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    std::cout << "===== Array и vector =====\n";

    std::array<std::unique_ptr<BaseVideoGame>, 4> initialGames{};

    initialGames[0] = std::make_unique<OfflineVideoGame>("Half-Life 2", "FPS", 399.0);

    initialGames[1] = std::make_unique<OnlineVideoGame>("Team Fortress 2", "FPS", 0.0);

    initialGames[2] = std::make_unique<OfflineVideoGame>("Minecraft", "Sandbox", 999.0);

    initialGames[3] = std::make_unique<OnlineVideoGame>("Counter-Strike 2", "Shooter", 0.0);

    std::cout << "Количество игр в array: " << initialGames.size() << '\n';

    std::vector<std::unique_ptr<BaseVideoGame>> games;

    games.reserve(initialGames.size());

    std::ranges::move(initialGames, std::back_inserter(games));

    std::cout << "Количество игр в vector: " << games.size() << '\n';

    std::cout << "\nСодержимое основной коллекции:\n";

    std::ranges::for_each(games, [](const auto& game)
        {
            game->PrintInfo();
            std::cout << '\n';
        });

    // 3. std::list
    std::cout << "\n===== List =====\n";

    std::list<std::string> operationHistory{
        "Создание игры",
        "Добавление в каталог",
        "Изменение цены"
    };

    operationHistory.push_back("Проверка наличия");

    std::ranges::for_each(operationHistory, [](const std::string& operation)
        {
            std::cout << operation << '\n';
        });

    std::cout << "\n===== Map =====\n";

    std::map<std::string, double> gameCatalog;

    std::ranges::for_each(games, [&gameCatalog](const auto& game)
        {
            gameCatalog.emplace(
                std::string(game->GetTitle()),
                game->GetPrice());
        });

    for (const auto& [title, price] : gameCatalog)
    {
        std::cout << title << " - " << price << '\n';
    }

    std::cout << "Поиск Minecraft в map: " << (gameCatalog.contains("Minecraft") ? "Найдена" : "Не найдена") << '\n';

    std::cout << "\n===== Span =====\n";

    std::span<const std::unique_ptr<BaseVideoGame>> gameView{ games };

    std::cout << "Количество элементов в span: " << gameView.size() << '\n';

    std::ranges::for_each(gameView, [](const auto& game)
        {
            std::cout << game->GetTitle() << '\n';
        });

    std::cout << "\n===== Min и max =====\n";

    auto minGame = std::min_element(
        games.begin(), games.end(),
        [](const auto& first, const auto& second)
        {
            return first->GetPrice() < second->GetPrice();
        });

    auto maxGame = std::max_element(
        games.begin(), games.end(),
        [](const auto& first, const auto& second)
        {
            return first->GetPrice() < second->GetPrice();
        });

    if (minGame != games.end() && maxGame != games.end())
    {
        std::cout << "Самая дешёвая игра: " << (*minGame)->GetTitle() << " - " << (*minGame)->GetPrice() << '\n';

        std::cout << "Самая дорогая игра: " << (*maxGame)->GetTitle() << " - " << (*maxGame)->GetPrice() << '\n';
    }

    std::cout << "\n===== Find =====\n";

    std::vector<std::string> genres{
        "FPS", "Sandbox", "RPG", "Strategy"
    };

    auto foundGenre = std::find(genres.begin(), genres.end(), "Sandbox");

    std::cout << "Поиск жанра Sandbox: " << (foundGenre != genres.end() ? "Найден" : "Не найден") << '\n';

    auto foundGame = std::find_if(
        games.begin(), games.end(),
        [](const auto& game)
        {
            return game->GetPrice() > 500.0;
        });

    if (foundGame != games.end())
    {
        std::cout << "Первая игра дороже 500: " << (*foundGame)->GetTitle() << '\n';
    }

    std::cout << "\n===== Copy =====\n";

    std::vector<std::string> copiedGenres;

    std::copy(genres.begin(), genres.end(), std::back_inserter(copiedGenres));

    std::ranges::for_each(copiedGenres, [](const std::string& genre)
        {
            std::cout << genre << '\n';
        });

    std::vector<std::string> expensiveGames;

    std::ranges::transform(
        games | std::views::filter(
            [](const auto& game)
            {
                return game->GetPrice() >= 500.0;
            }),
        std::back_inserter(expensiveGames),
        [](const auto& game)
        {
            return std::string(game->GetTitle());
        });

    std::cout << "Игры стоимостью от 500:\n";

    std::ranges::for_each(expensiveGames, [](const std::string& title)
        {
            std::cout << title << '\n';
        });

    std::cout << "\n===== Remove =====\n";

    auto removePosition = std::remove(genres.begin(), genres.end(), "RPG");

    genres.erase(removePosition, genres.end());

    std::cout << "Жанры после удаления RPG:\n";

    std::ranges::for_each(genres, [](const std::string& genre)
        {
            std::cout << genre << '\n';
        });

    auto removeGamePosition = std::remove_if(
        games.begin(), games.end(),
        [](const auto& game)
        {
            return game->GetPrice() == 0.0;
        });

    games.erase(removeGamePosition, games.end());

    std::cout << "Игры после удаления бесплатных:\n";

    std::ranges::for_each(games, [](const auto& game)
        {
            std::cout << game->GetTitle() << " - " << game->GetPrice() << '\n';
        });

    std::cout << "\n===== Sort =====\n";

    std::sort(
        games.begin(), games.end(),
        [](const auto& first, const auto& second)
        {
            return first->GetPrice() < second->GetPrice();
        });

    std::cout << "Игры после сортировки по цене:\n";

    std::ranges::for_each(games, [](const auto& game)
        {
            std::cout << game->GetTitle() << " - " << game->GetPrice() << '\n';
        });

    std::cout << "\n===== Filter =====\n";

    auto availableGames = games | std::views::filter(
        [](const auto& game)
        {
            return game->GetPrice() >= 300.0;
        });

    std::ranges::for_each(availableGames, [](const auto& game)
        {
            std::cout << "Игра дороже 300: " << game->GetTitle() << '\n';
        });

    std::cout << "\n===== Transform =====\n";

    std::vector<double> discountedPrices;

    std::transform(
        games.begin(), games.end(),
        std::back_inserter(discountedPrices),
        [](const auto& game)
        {
            return game->GetPrice() * 0.9;
        });

    std::cout << "Цены со скидкой 10%:\n";

    std::ranges::for_each(discountedPrices, [](double price)
        {
            std::cout << price << '\n';
        });

    auto gameTitles = games | std::views::transform(
        [](const auto& game)
        {
            return game->GetTitle();
        });

    std::ranges::for_each(gameTitles, [](std::string_view title)
        {
            std::cout << "Название: " << title << '\n';
        });

    bool hasExpensiveGame = std::any_of(
        games.begin(), games.end(),
        [](const auto& game)
        {
            return game->GetPrice() > 900.0;
        });

    std::cout << "Есть игра дороже 900: " << (hasExpensiveGame ? "Да" : "Нет") << '\n';

    std::cout << "\n===== Variant и visit =====\n";

    using Payment = std::variant<
        CashPayment,
        CardPayment,
        BonusPayment
    >;

    std::vector<Payment> payments{
        CashPayment{ 500.0 },
        CardPayment{ 700.0, "1234" },
        BonusPayment{ 250 }
    };

    std::ranges::for_each(payments, [](const Payment& payment)
        {
            std::visit([](const auto& value)
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (std::is_same_v<T, CashPayment>)
                    {
                        std::cout << "Оплата наличными: "
                            << value.amount << '\n';
                    }
                    else if constexpr (std::is_same_v<T, CardPayment>)
                    {
                        std::cout << "Оплата картой: "
                            << value.amount
                            << ", карта: "
                            << value.cardNumber << '\n';
                    }
                    else if constexpr (std::is_same_v<T, BonusPayment>)
                    {
                        std::cout << "Оплата бонусами: "
                            << value.points << " баллов\n";
                    }
                }, payment);
        });

    std::cout << "\n===== Захват переменных =====\n";

    double discount = 10.0;

    auto captureByValue = [discount]()
        {
            return discount;
        };

    auto captureByReference = [&discount]()
        {
            return discount;
        };

    std::cout << "Исходная скидка: " << discount << '\n';

    discount = 25.0;

    std::cout << "После изменения скидки:\n";

    std::cout << "Захват по значению: " << captureByValue() << '\n';

    std::cout << "Захват по ссылке: " << captureByReference() << '\n';

    std::cout << "\n===== Захват this =====\n";

    GameStoreDemo store;

    store.PrintDiscountedPrice(1000.0);

    std::cout << "\n===== Function =====\n";

    GamePromotion promotion(
        [](double price)
        {
            return price * 0.8;
        });

    std::cout << "Первое поведение (скидка 20%): " << promotion.Calculate(1000.0) << '\n';

    promotion.SetBehavior(
        [](double price)
        {
            return price * 0.5;
        });

    std::cout << "Новое поведение (скидка 50%): " << promotion.Calculate(1000.0) << '\n';

    std::cout << "\n===== Обобщенная лямбда =====\n";

    auto printContainer = [](const auto& container)
        {
            std::cout << "Содержимое контейнера:\n";

            std::ranges::for_each(container, [](const auto& value)
                {
                    std::cout << value << '\n';
                });
        };

    std::vector<int> numbers{ 10, 20, 30 };

    std::list<std::string> names{
        "Minecraft", "Half-Life 2", "Counter-Strike 2"
    };

    printContainer(numbers);

    printContainer(names);

    std::cout << "\n===== Конец программы =====\n";

    return 0;
}