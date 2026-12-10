#pragma once

namespace game_store
{
    class ILendable
    {
    public:
        virtual ~ILendable() = default;

        virtual void Borrow() = 0;

        virtual void Return() = 0;

        [[nodiscard]] virtual bool IsBorrowed() const = 0;
    };
}