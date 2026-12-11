#pragma once

#include "basevideogame.hpp"
#include "ilendable.hpp"

namespace game_store
{
    class OfflineVideoGame : public BaseVideoGame, public ILendable
    {
    private:
        bool m_isBorrowed{};

    public:
        OfflineVideoGame(std::string_view title, std::string_view genre, double price);

        OfflineVideoGame();

        OfflineVideoGame(const OfflineVideoGame& other);

        OfflineVideoGame(OfflineVideoGame&& other) noexcept;

        OfflineVideoGame& operator=(const OfflineVideoGame& other);

        OfflineVideoGame& operator=(OfflineVideoGame&& other) noexcept;

        ~OfflineVideoGame() noexcept override;

        void Describe() const override;

        void ShowType() const;

        [[nodiscard]] std::string GetPlatform() const override;

        [[nodiscard]] std::unique_ptr<BaseVideoGame> Clone() const override;

        void PrintInfo() const;

        void Borrow() override;

        void Return() override;

        [[nodiscard]] bool IsBorrowed() const override;

        void PrintTo(std::ostream& output) const override;
    };
}