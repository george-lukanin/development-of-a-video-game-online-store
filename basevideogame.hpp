#pragma once

#include <compare>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>

namespace game_store
{
    class BaseVideoGame
    {
    protected:
        std::string m_title{};
        std::string m_genre{};
        double m_price{};

        std::shared_ptr<std::string> m_description{};

    private:
        inline static int s_objectCount = 0;

    public:
        BaseVideoGame(std::string_view title, std::string_view genre, double price, std::string_view description);

        BaseVideoGame();

        BaseVideoGame(const BaseVideoGame& other);

        BaseVideoGame(BaseVideoGame&& other) noexcept;

        BaseVideoGame& operator=(const BaseVideoGame& other);

        BaseVideoGame& operator=(BaseVideoGame&& other) noexcept;

        virtual ~BaseVideoGame() noexcept;

        [[nodiscard]] std::string_view GetTitle() const;

        [[nodiscard]] std::string_view GetGenre() const;

        [[nodiscard]] double GetPrice() const;

        [[nodiscard]] std::string GetDescription() const;

        void ChangePrice(double newPrice);

        virtual void Describe() const;

        void ShowType() const;

        [[nodiscard]] virtual std::unique_ptr<BaseVideoGame> Clone() const = 0;

        [[nodiscard]] virtual std::string GetPlatform() const = 0;

        void PrintInfo() const;

        static int GetObjectCount();

        void ShareDescriptionWith(BaseVideoGame& other);

        void ProcessTitle() const;

        [[nodiscard]] bool Matches(std::string_view title) const;

        [[nodiscard]] bool Matches(double price) const;

        [[nodiscard]] bool operator==(const BaseVideoGame& other) const;

        [[nodiscard]] std::partial_ordering operator<=>(const BaseVideoGame& other) const;

        virtual void PrintTo(std::ostream& output) const;

        friend std::ostream& operator<<(std::ostream& output, const BaseVideoGame& game);
    };
}