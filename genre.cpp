#include "genre.hpp"
#include <utility>

namespace game_store
{
    Genre::Genre(std::string name) : m_name(name.empty() ? "Без жанра" : std::move(name)) {}

    const std::string& Genre::GetName() const { return m_name; }
}