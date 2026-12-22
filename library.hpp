#pragma once

#include "digitallicense.hpp"
#include <vector>

namespace game_store
{
    class Library
    {
        std::vector<DigitalLicense> m_licenses;

    public:
        void AddLicense(const DigitalLicense& license);

        const std::vector<DigitalLicense>& GetLicenses() const;
    };
}