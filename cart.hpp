#pragma once

#include "basevideogame.hpp"
#include <memory>
#include <vector>

namespace game_store
{
    class Cart
    {
        std::vector<std::shared_ptr<BaseVideoGame>> m_items;

        static constexpr std::size_t MaxItems = 10;

    public:
        void AddGame(std::shared_ptr<BaseVideoGame> game);

        void RemoveGame(int gameId);

        double CalculateTotal() const;

        void Clear();

        std::size_t Count() const;

        const std::vector<std::shared_ptr<BaseVideoGame>>& GetItems() const;
    };
}