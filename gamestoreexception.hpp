#pragma once

#include <stdexcept>
#include <string>

namespace game_store
{
    class GameStoreException : public std::runtime_error
    {
    public:
        explicit GameStoreException(const std::string& message)
            : std::runtime_error(message)
        {
        }
    };
}