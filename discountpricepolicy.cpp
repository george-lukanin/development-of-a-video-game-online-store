#include "discountpricepolicy.hpp"
#include "gamestoreexception.hpp"

namespace game_store
{
    DiscountPricePolicy::DiscountPricePolicy(double percent) : m_percent(percent)
    {
        if (percent < 0 || percent > 100)
            throw GameStoreException("Скидка должна быть от 0 до 100%.");
    }

    double DiscountPricePolicy::CalculatePrice(double price) const
    {
        return price * (1.0 - m_percent / 100.0);
    }
}