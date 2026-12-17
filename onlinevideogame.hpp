#pragma once

#include "basevideogame.hpp"
#include "ilendable.hpp"

namespace game_store
{
    class OnlineVideoGame final : public BaseVideoGame, public ILendable
    {
    private:
        bool m_isBorrowed{};

    public:
        OnlineVideoGame(std::string_view title, std::string_view genre, double price);

        OnlineVideoGame();

        ~OnlineVideoGame() noexcept override;

        void Describe() const override;

        void ShowType() const;

        [[nodiscard]] std::string GetPlatform() const override;

        [[nodiscard]] std::unique_ptr<BaseVideoGame> Clone() const override;

        void Borrow() override;

        void Return() override;

        [[nodiscard]] bool IsBorrowed() const override;

        void PrintTo(std::ostream& output) const override;
    };
}