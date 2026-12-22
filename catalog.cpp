#include "catalog.hpp"
#include "gamestoreexception.hpp"
#include <algorithm>
#include <cctype>

namespace game_store
{
    void Catalog::Add(std::shared_ptr<BaseVideoGame> game)
    {
        if (!game)
            throw GameStoreException("Нельзя добавить пустую игру.");

        if (FindById(game->GetId()))
            throw GameStoreException("Игра с таким ID уже есть в каталоге.");

        m_games.push_back(std::move(game));
    }

    std::shared_ptr<BaseVideoGame> Catalog::FindById(int id) const
    {
        for (const auto& game : m_games)
            if (game->GetId() == id)
                return game;

        return nullptr;
    }

    std::vector<std::shared_ptr<BaseVideoGame>> Catalog::Search(const std::string& text) const
    {
        auto lower = [](std::string s)
            {
                std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c)
                    {
                        return static_cast<char>(std::tolower(c));
                    });

                return s;
            };


        const auto query = lower(text);

        std::vector<std::shared_ptr<BaseVideoGame>> result;

        for (const auto& game : m_games)
            if (lower(game->GetTitle()).find(query) != std::string::npos || lower(game->GetGenre().GetName()).find(query) != std::string::npos)
                result.push_back(game);

        return result;
    }

    const std::vector<std::shared_ptr<BaseVideoGame>>& Catalog::GetGames() const {
        return m_games;
    }
}