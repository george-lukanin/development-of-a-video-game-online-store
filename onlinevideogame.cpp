#include "onlinevideogame.hpp"
#include "gamestoreexception.hpp"

#include <iostream>

namespace game_store
{
    OnlineVideoGame::OnlineVideoGame(std::string_view title, std::string_view genre, double price) : BaseVideoGame(title, genre, price, "Онлайн-видеоигра с сетевым режимом")
    {
        std::cout << "Создана онлайн-видеоигра: " << m_title << '\n';
    }

    OnlineVideoGame::OnlineVideoGame() : OnlineVideoGame("Unknown Online", "Online", 0.0)
    {
    }

    OnlineVideoGame::~OnlineVideoGame() noexcept
    {
        std::cout << "Уничтожается онлайн-видеоигра: " << m_title << '\n';
    }

    void OnlineVideoGame::Describe() const
    {
        std::cout << "Онлайн-игра: " << m_title << ", жанр: " << m_genre << ", стоимость: " << m_price << '\n';
    }

    void OnlineVideoGame::ShowType() const
    {
        std::cout << "Тип: онлайн-видеоигра (метод класса)\n";
    }

    std::string OnlineVideoGame::GetPlatform() const
    {
        return "Online / Multiplayer";
    }

    std::unique_ptr<BaseVideoGame> OnlineVideoGame::Clone() const
    {
        return std::make_unique<OnlineVideoGame>(*this);
    }

    void OnlineVideoGame::Borrow()
    {
        if (m_isBorrowed)
        {
            throw GameStoreException("Эта онлайн-игра уже выдана напрокат.");
        }

        m_isBorrowed = true;

        std::cout << "Онлайн-игра \"" << m_title << "\" выдана напрокат.\n";
    }

    void OnlineVideoGame::Return()
    {
        if (!m_isBorrowed)
        {
            throw GameStoreException("Нельзя вернуть игру, которая не была выдана.");
        }

        m_isBorrowed = false;

        std::cout << "Онлайн-игра \"" << m_title << "\" возвращена.\n";
    }

    bool OnlineVideoGame::IsBorrowed() const
    {
        return m_isBorrowed;
    }

    void OnlineVideoGame::PrintTo(std::ostream& output) const
    {
        output << "Онлайн-видеоигра: " << m_title << ", жанр: " << m_genre << ", цена: " << m_price << ", платформа: " << GetPlatform() << ", статус проката: " << (m_isBorrowed ? "Выдана" : "Доступна");
    }
}