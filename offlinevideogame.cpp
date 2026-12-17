#include "offlinevideogame.hpp"
#include "gamestoreexception.hpp"

#include <iostream>
#include <utility>

namespace game_store
{
    OfflineVideoGame::OfflineVideoGame(std::string_view title, std::string_view genre, double price) : BaseVideoGame(title, genre, price, "Оффлайн-видеоигра")
    {
        std::cout << "Создана оффлайн-видеоигра: " << m_title << '\n';
    }

    OfflineVideoGame::OfflineVideoGame() : OfflineVideoGame("Unknown", "Unknown", 0.0)
    {
    }

    OfflineVideoGame::OfflineVideoGame(const OfflineVideoGame& other) : BaseVideoGame(other), m_isBorrowed{ other.m_isBorrowed }
    {
        std::cout << "Копирование OfflineVideoGame: " << m_title << '\n';
    }

    OfflineVideoGame::OfflineVideoGame(OfflineVideoGame&& other) noexcept : BaseVideoGame(std::move(other)), m_isBorrowed{ other.m_isBorrowed }
    {
        other.m_isBorrowed = false;

        std::cout << "Перемещение OfflineVideoGame\n";
    }

    OfflineVideoGame& OfflineVideoGame::operator=(const OfflineVideoGame& other)
    {
        if (this == &other)
        {
            return *this;
        }

        BaseVideoGame::operator=(other);
        m_isBorrowed = other.m_isBorrowed;

        return *this;
    }

    OfflineVideoGame& OfflineVideoGame::operator=(OfflineVideoGame&& other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }

        BaseVideoGame::operator=(std::move(other));

        m_isBorrowed = other.m_isBorrowed;
        other.m_isBorrowed = false;

        return *this;
    }

    OfflineVideoGame::~OfflineVideoGame() noexcept
    {
        std::cout << "Уничтожается видеоигра: " << m_title << '\n';
    }

    void OfflineVideoGame::Describe() const
    {
        BaseVideoGame::Describe();

        std::cout << "Тип: оффлайн-видеоигра\n";
    }

    void OfflineVideoGame::ShowType() const
    {
        std::cout << "Тип: оффлайн-видеоигра (метод класса)\n";
    }

    std::string OfflineVideoGame::GetPlatform() const
    {
        return "PC / Console";
    }

    std::unique_ptr<BaseVideoGame> OfflineVideoGame::Clone() const
    {
        return std::make_unique<OfflineVideoGame>(*this);
    }

    void OfflineVideoGame::PrintInfo() const
    {
        BaseVideoGame::PrintInfo();
    }

    void OfflineVideoGame::Borrow()
    {
        if (m_isBorrowed)
        {
            throw GameStoreException("Эта видеоигра уже выдана напрокат.");
        }

        m_isBorrowed = true;

        std::cout << "Оффлайн-игра \"" << m_title << "\" выдана напрокат.\n";
    }

    void OfflineVideoGame::Return()
    {
        if (!m_isBorrowed)
        {
            throw GameStoreException("Нельзя вернуть игру, которая не была выдана.");
        }

        m_isBorrowed = false;

        std::cout << "Оффлайн-игра \"" << m_title << "\" возвращена.\n";
    }

    bool OfflineVideoGame::IsBorrowed() const
    {
        return m_isBorrowed;
    }

    void OfflineVideoGame::PrintTo(std::ostream& output) const
    {
        output << "Оффлайн-видеоигра: " << m_title << ", жанр: " << m_genre << ", цена: " << m_price << ", платформа: " << GetPlatform() << ", статус проката: " << (m_isBorrowed ? "Выдана" : "Доступна");
    }
}