#pragma once

#include "basevideogame.hpp"
#include <memory>
#include <string>
#include <vector>

namespace game_store
{
    class Catalog
    {
        std::vector<std::shared_ptr<BaseVideoGame>> m_games;

    public:
        void Add(std::shared_ptr<BaseVideoGame> game);

        std::shared_ptr<BaseVideoGame> FindById(int id) const;

        std::vector<std::shared_ptr<BaseVideoGame>> Search(const std::string& text) const;

        const std::vector<std::shared_ptr<BaseVideoGame>>& GetGames() const;
    };
}