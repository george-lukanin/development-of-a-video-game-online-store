#pragma once

#include <string>

namespace game_store
{
    class Discount
    {
        std::string m_name;

        double m_percent;

    public:
        Discount(std::string name, double percent);

        const std::string& GetName() const;

        double GetPercent() const;
    };
}