#pragma once

#include <string>

namespace game_store
{
    class Genre
    {
        std::string m_name;

    public:
        explicit Genre(std::string name);

        const std::string& GetName() const;
    };
}