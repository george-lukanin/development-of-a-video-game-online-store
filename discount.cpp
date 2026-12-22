#include "discount.hpp"
#include "gamestoreexception.hpp"
#include <utility>

namespace game_store
{
    Discount::Discount(std::string name, double percent) : m_name(std::move(name)), m_percent(percent)
    {
        if (percent < 0 || percent > 100)
            throw GameStoreException("Скидка должна быть от 0 до 100%.");
    }

    const std::string& Discount::GetName() const { return m_name; }

    double Discount::GetPercent() const { return m_percent; }
}