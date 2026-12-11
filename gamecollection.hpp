#pragma once

#include "ilendable.hpp"

#include <concepts>
#include <cstddef>
#include <stdexcept>

namespace game_store
{
    template <typename T>
    concept LendableType = std::derived_from<T, ILendable>;

    template <LendableType T, std::size_t Capacity>
    class GameCollection
    {
    private:
        T* m_games[Capacity]{};

        std::size_t m_size{};

    public:
        void Add(T& game)
        {
            if (m_size >= Capacity)
            {
                throw std::overflow_error("Коллекция игр заполнена.");
            }

            m_games[m_size] = &game;

            ++m_size;
        }

        void BorrowAll()
        {
            for (std::size_t i = 0; i < m_size; ++i)
            {
                if (!m_games[i]->IsBorrowed())
                {
                    m_games[i]->Borrow();
                }
            }
        }

        void ReturnAll()
        {
            for (std::size_t i = 0; i < m_size; ++i)
            {
                if (m_games[i]->IsBorrowed())
                {
                    m_games[i]->Return();
                }
            }
        }

        [[nodiscard]] std::size_t GetSize() const
        {
            return m_size;
        }

        template <typename Predicate>
            requires std::predicate<Predicate, const T&>
        [[nodiscard]] std::size_t CountIf(Predicate predicate) const
        {
            std::size_t count = 0;

            for (std::size_t i = 0; i < m_size; ++i)
            {
                if (predicate(*m_games[i]))
                {
                    ++count;
                }
            }

            return count;
        }
    };
}