#pragma once

#include "genre.hpp"
#include "ipricepolicy.hpp"
#include <memory>
#include <string>

namespace game_store
{
    class BaseVideoGame
    {
        std::unique_ptr<IPricePolicy> m_policy;

    private:
        int m_id;

        std::string m_title;

        Genre m_genre;

        double m_price;

        std::string m_description;

        bool m_available{ true };

    public:
        BaseVideoGame(int id, std::string title, Genre genre, double price, std::string description);

        virtual ~BaseVideoGame() = default;

        int GetId() const;

        const std::string& GetTitle() const;

        const Genre& GetGenre() const;

        double GetPrice() const;

        double GetEffectivePrice() const;

        const std::string& GetDescription() const;

        bool IsAvailableForSale() const;

        void SetAvailability(bool available);

        void ChangePrice(double price);

        void SetDiscount(double percent);

        void ClearDiscount();

        virtual std::string GetPlatform() const = 0;
    };
}