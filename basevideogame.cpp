#include "basevideogame.hpp"
#include "gamestoreexception.hpp"

#include <utility>

namespace game_store
{
    BaseVideoGame::BaseVideoGame(std::string_view title, std::string_view genre, double price, std::string_view description) : m_title{ title }, m_genre{ genre }, m_price{ price >= 0.0 ? price : 0.0 }, m_description{ std::make_shared<std::string>(description) }
    {
        if (price < 0.0)
        {
            throw GameStoreException("Цена игры не может быть отрицательной.");
        }

        ++s_objectCount;

        std::cout << "Конструктор BaseVideoGame: " << m_title << '\n';
    }

    BaseVideoGame::BaseVideoGame() : BaseVideoGame("Unknown", "Unknown", 0.0, "Описание отсутствует")
    {
    }

    BaseVideoGame::BaseVideoGame(const BaseVideoGame& other) : m_title{ other.m_title }, m_genre{ other.m_genre }, m_price{ other.m_price }, m_description{ std::make_shared<std::string>(*other.m_description) }
    {
        ++s_objectCount;
    }

    BaseVideoGame::BaseVideoGame(BaseVideoGame&& other) noexcept : m_title{ std::move(other.m_title) }, m_genre{ std::move(other.m_genre) }, m_price{ other.m_price }, m_description{ std::move(other.m_description) }
    {
        ++s_objectCount;
    }

    BaseVideoGame& BaseVideoGame::operator=(const BaseVideoGame& other)
    {
        if (this == &other)
        {
            return *this;
        }

        m_title = other.m_title;
        m_genre = other.m_genre;
        m_price = other.m_price;
        m_description = std::make_shared<std::string>(*other.m_description);

        return *this;
    }

    BaseVideoGame& BaseVideoGame::operator=(BaseVideoGame&& other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }

        m_title = std::move(other.m_title);
        m_genre = std::move(other.m_genre);
        m_price = other.m_price;
        m_description = std::move(other.m_description);

        return *this;
    }

    BaseVideoGame::~BaseVideoGame() noexcept
    {
        --s_objectCount;
    }

    std::string_view BaseVideoGame::GetTitle() const
    {
        return m_title;
    }

    std::string_view BaseVideoGame::GetGenre() const
    {
        return m_genre;
    }

    double BaseVideoGame::GetPrice() const
    {
        return m_price;
    }

    std::string BaseVideoGame::GetDescription() const
    {
        return m_description ? *m_description : "";
    }

    void BaseVideoGame::ChangePrice(double newPrice)
    {
        if (newPrice < 0.0)
        {
            throw GameStoreException("Новая цена не может быть отрицательной.");
        }

        m_price = newPrice;

        std::cout << "Цена игры \"" << m_title << "\" изменена на " << m_price << '\n';
    }

    void BaseVideoGame::Describe() const
    {
        std::cout << "Видеоигра: " << m_title << ", жанр: " << m_genre << ", цена: " << m_price << '\n';
    }

    void BaseVideoGame::ShowType() const
    {
        std::cout << "Тип: BaseVideoGame\n";
    }

    void BaseVideoGame::PrintInfo() const
    {
        Describe();

        std::cout << "Платформа: " << GetPlatform() << '\n';
        std::cout << "Описание: " << GetDescription() << '\n';
    }

    int BaseVideoGame::GetObjectCount()
    {
        return s_objectCount;
    }

    void BaseVideoGame::ShareDescriptionWith(BaseVideoGame& other)
    {
        other.m_description = m_description;
    }

    void BaseVideoGame::ProcessTitle() const
    {
        std::string fullTitle = m_title + " - " + m_genre;

        std::cout << "Полное название: " << fullTitle << '\n';

        std::size_t position = fullTitle.find(m_genre);

        if (position != std::string::npos)
        {
            std::cout << "Жанр найден в позиции: " << position << '\n';
        }

        std::cout << "Первые символы названия: " << m_title.substr(0, 3) << '\n';
    }

    bool BaseVideoGame::Matches(std::string_view title) const
    {
        return m_title == title;
    }

    bool BaseVideoGame::Matches(double price) const
    {
        return m_price == price;
    }

    bool BaseVideoGame::operator==(const BaseVideoGame& other) const
    {
        return m_title == other.m_title && m_genre == other.m_genre && m_price == other.m_price;
    }

    std::partial_ordering BaseVideoGame::operator<=>(const BaseVideoGame& other) const
    {
        if (auto result = m_title <=> other.m_title; result != 0)
        {
            return result;
        }

        if (auto result = m_genre <=> other.m_genre; result != 0)
        {
            return result;
        }

        return m_price <=> other.m_price;
    }

    void BaseVideoGame::PrintTo(std::ostream& output) const
    {
        output << "Видеоигра: " << m_title << ", жанр: " << m_genre << ", цена: " << m_price << ", платформа: " << GetPlatform() << ", описание: " << GetDescription();
    }

    std::ostream& operator<<(std::ostream& output, const BaseVideoGame& game)
    {
        game.PrintTo(output);

        return output;
    }
}