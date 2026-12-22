#include "basevideogame.hpp"
#include "gamestoreexception.hpp"
#include "regularpricepolicy.hpp"
#include "discountpricepolicy.hpp"
#include <utility>

namespace game_store
{
    BaseVideoGame::BaseVideoGame(int id, std::string title, Genre genre, double price, std::string description) :
        m_policy(std::make_unique<RegularPricePolicy>()),
        m_id(id),
        m_title(std::move(title)),
        m_genre(std::move(genre)),
        m_price(price),
        m_description(std::move(description))
    {
        if (price < 0) throw GameStoreException("Цена не может быть отрицательной.");
    }

    int BaseVideoGame::GetId() const
    {
        return m_id;
    }

    const std::string& BaseVideoGame::GetTitle() const
    {
        return m_title;
    }

    const Genre& BaseVideoGame::GetGenre() const
    {
        return m_genre;
    }

    double BaseVideoGame::GetPrice() const
    {
        return m_price;
    }

    double BaseVideoGame::GetEffectivePrice() const
    {
        return m_policy->CalculatePrice(m_price);
    }

    const std::string& BaseVideoGame::GetDescription() const
    {
        return m_description;
    }

    bool BaseVideoGame::IsAvailableForSale() const
    {
        return m_available;
    }

    void BaseVideoGame::SetAvailability(bool available)
    {
        m_available = available;
    }

    void BaseVideoGame::ChangePrice(double price)
    {
        if (price < 0) throw GameStoreException("Цена не может быть отрицательной.");
        m_price = price;
    }

    void BaseVideoGame::SetDiscount(double percent)
    {
        m_policy = std::make_unique<DiscountPricePolicy>(percent);
    }

    void BaseVideoGame::ClearDiscount()
    {
        m_policy = std::make_unique<RegularPricePolicy>();
    }

    std::string BaseVideoGame::GetPlatform() const
    {
        return "PC / Console";
    }
}