#pragma once

#include "basevideogame.hpp"

namespace game_store
{
    class OnlineVideoGame final : public BaseVideoGame
    {
    public:
        using BaseVideoGame::BaseVideoGame;

        std::string GetPlatform() const override;
    };
}