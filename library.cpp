#include "library.hpp"
#include <algorithm>

namespace game_store
{
    void Library::AddLicense(const DigitalLicense& license)
    {
        const auto exists = std::any_of(m_licenses.begin(), m_licenses.end(), [&](const auto& x)
            {
                return x.GetBuyerId() == license.GetBuyerId() && x.GetGameId() == license.GetGameId();
            });

        if (!exists)
            m_licenses.push_back(license);
    }

    const std::vector<DigitalLicense>& Library::GetLicenses() const
    {
        return m_licenses;
    }
}