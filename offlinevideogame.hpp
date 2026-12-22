#pragma once

#include "basevideogame.hpp"

namespace game_store
{
    class OfflineVideoGame final : public BaseVideoGame
    {
    public:
        using BaseVideoGame::BaseVideoGame;

        std::string GetPlatform() const override;
    };
}