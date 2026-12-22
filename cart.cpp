#include "cart.hpp"
#include "gamestoreexception.hpp"
#include <algorithm>

namespace game_store
{
    void Cart::AddGame(std::shared_ptr<BaseVideoGame> game)
    {
        if (!game || !game->IsAvailableForSale())
            throw GameStoreException("Игра недоступна для продажи.");

        if (m_items.size() >= MaxItems)
            throw GameStoreException("Достигнут лимит корзины.");

        if (std::any_of(m_items.begin(), m_items.end(), [&](const auto& item) { return item->GetId() == game->GetId(); }))
            throw GameStoreException("Эта игра уже находится в корзине.");

        m_items.push_back(std::move(game));
    }

    void Cart::RemoveGame(int gameId)
    {
        auto it = std::find_if(m_items.begin(), m_items.end(), [&](const auto& item) { return item->GetId() == gameId; });

        if (it == m_items.end())
            throw GameStoreException("Игры нет в корзине.");

        m_items.erase(it);
    }

    double Cart::CalculateTotal() const
    {
        double total = 0;

        for (const auto& item : m_items) total += item->GetEffectivePrice();

        return total;
    }

    void Cart::Clear()
    {
        m_items.clear();
    }

    std::size_t Cart::Count() const
    {
        return m_items.size();
    }

    const std::vector<std::shared_ptr<BaseVideoGame>>& Cart::GetItems() const
    {
        return m_items;
    }
}