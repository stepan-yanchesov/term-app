#pragma once

#include <algorithm>
#include <concepts>
#include <functional>
#include <iostream>
#include <iterator>
#include <memory>
#include <numeric>
#include <ranges>
#include <stdexcept>
#include <string>
#include <vector>
#include "BaseShip.hpp"
#include "PortOperationException.hpp"

namespace seaport
{
    template <typename T>
        requires std::derived_from<T, BaseShip>
    class FleetRegistry
    {
    private:
        std::string m_registryTitle;
        double m_heavyDisplacementThreshold{ 20000.0 };
        std::vector<std::unique_ptr<T>> m_ships;

    public:
        explicit FleetRegistry(std::string title, double heavyThreshold = 20000.0)
            : m_registryTitle(std::move(title)),
            m_heavyDisplacementThreshold(heavyThreshold)
        {
        }

        void AddShip(std::unique_ptr<T> ship)
        {
            if (!ship)
            {
                throw PortOperationException("Нельзя добавить пустой указатель на судно в реестр!", m_registryTitle, 501);
            }
            m_ships.push_back(std::move(ship));
        }

        [[nodiscard]] std::size_t Count() const noexcept
        {
            return m_ships.size();
        }

        [[nodiscard]] const std::string& GetTitle() const noexcept
        {
            return m_registryTitle;
        }

        [[nodiscard]] T& operator[](std::size_t index)
        {
            if (index >= m_ships.size())
            {
                throw std::out_of_range("Индекс судна выходит за границы реестра!");
            }
            return *m_ships[index];
        }

        [[nodiscard]] const T& operator[](std::size_t index) const
        {
            if (index >= m_ships.size())
            {
                throw std::out_of_range("Индекс судна выходит за границы реестра!");
            }
            return *m_ships[index];
        }

        [[nodiscard]] long long CountHeavyShips() const
        {
            return std::ranges::count_if(m_ships, [this](const std::unique_ptr<T>& ship)
                {
                    return ship->GetDisplacement() >= m_heavyDisplacementThreshold;
                });
        }

        void SortByPortFee()
        {
            std::ranges::sort(m_ships, [](const std::unique_ptr<T>& left, const std::unique_ptr<T>& right)
                {
                    return left->CalculateFinalPortFee() < right->CalculateFinalPortFee();
                });
        }

        [[nodiscard]] const T* FindFirst(const std::function<bool(const T&)>& predicate) const
        {
            auto it = std::ranges::find_if(m_ships, [&predicate](const std::unique_ptr<T>& ship)
                {
                    return predicate(*ship);
                });

            return (it != m_ships.end()) ? it->get() : nullptr;
        }

        [[nodiscard]] const T* FindMinFeeShip() const
        {
            if (m_ships.empty()) return nullptr;
            auto it = std::ranges::min_element(m_ships, [](const auto& a, const auto& b)
                {
                    return a->CalculateFinalPortFee() < b->CalculateFinalPortFee();
                });
            return it->get();
        }

        [[nodiscard]] const T* FindMaxFeeShip() const
        {
            if (m_ships.empty()) return nullptr;
            auto it = std::ranges::max_element(m_ships, [](const auto& a, const auto& b)
                {
                    return a->CalculateFinalPortFee() < b->CalculateFinalPortFee();
                });
            return it->get();
        }

        [[nodiscard]] bool HasAnyShipAtSea() const
        {
            return std::ranges::any_of(m_ships, [](const auto& ship)
                {
                    return ship->IsAtSea();
                });
        }

        std::size_t RemoveShipsAtSea()
        {
            return std::erase_if(m_ships, [](const auto& ship)
                {
                    return ship->IsAtSea();
                });
        }

        void PrintAll() const
        {
            std::cout << "=== Реестр: " << m_registryTitle << " (единиц флота: " << m_ships.size() << ") ===\n";
            std::ranges::for_each(m_ships, [](const std::unique_ptr<T>& ship)
                {
                    std::cout << "  * " << *ship << "\n";
                });
        }

        [[nodiscard]] std::vector<const T*> GetView() const
        {
            std::vector<const T*> view;
            view.reserve(m_ships.size());
            std::ranges::transform(m_ships, std::back_inserter(view), [](const std::unique_ptr<T>& ship)
                {
                    return ship.get();
                });
            return view;
        }
    };
}