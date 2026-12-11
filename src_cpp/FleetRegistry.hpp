#pragma once

#include <algorithm>
#include <concepts>
#include <functional>
#include <iostream>
#include <memory>
#include <numeric>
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
        std::vector<std::unique_ptr<T>> m_ships;

    public:
        explicit FleetRegistry(std::string title)
            : m_registryTitle(std::move(title))
        {
        }

        template <typename TagType>
        void PrintSummaryWithTag(const TagType& tag) const
        {
            std::cout << "[" << tag << "] Реестр \"" << m_registryTitle
                << "\" | Количество судов: " << m_ships.size()
                << " | Общий сбор: " << CalculateTotalRegistryFee() << " у.е.\n";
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

        [[nodiscard]] double CalculateTotalRegistryFee() const
        {
            return std::accumulate(
                m_ships.begin(),
                m_ships.end(),
                0.0,
                [](double acc, const std::unique_ptr<T>& ship)
                {
                    return acc + ship->CalculateFinalPortFee();
                });
        }

        void SortByPortFee()
        {
            std::sort(
                m_ships.begin(),
                m_ships.end(),
                [](const std::unique_ptr<T>& a, const std::unique_ptr<T>& b)
                {
                    return *a < *b;
                });
        }

        [[nodiscard]] const T* FindFirst(const std::function<bool(const T&)>& predicate) const
        {
            auto it = std::find_if(
                m_ships.begin(),
                m_ships.end(),
                [&predicate](const std::unique_ptr<T>& ship)
                {
                    return predicate(*ship);
                });

            return (it != m_ships.end()) ? it->get() : nullptr;
        }

        void PrintAll() const
        {
            std::cout << "=== Реестр: " << m_registryTitle << " (единиц флота: " << m_ships.size() << ") ===\n";
            std::for_each(
                m_ships.begin(),
                m_ships.end(),
                [](const std::unique_ptr<T>& ship)
                {
                    std::cout << "  * " << *ship << "\n";
                });
        }

        [[nodiscard]] std::vector<const T*> GetView() const
        {
            std::vector<const T*> view;
            view.reserve(m_ships.size());
            std::transform(
                m_ships.begin(),
                m_ships.end(),
                std::back_inserter(view),
                [](const std::unique_ptr<T>& ship)
                {
                    return ship.get();
                });
            return view;
        }
    };

    template <typename T, typename MetricExtractor>
        requires std::derived_from<T, BaseShip>&& std::invocable<MetricExtractor, const T&>
    [[nodiscard]] const T* FindMaxByMetric(const std::vector<const T*>& ships, MetricExtractor extractor)
    {
        if (ships.empty())
        {
            return nullptr;
        }

        auto maxIt = std::max_element(
            ships.begin(),
            ships.end(),
            [&extractor](const T* a, const T* b)
            {
                return extractor(*a) < extractor(*b);
            });

        return *maxIt;
    }
    template <typename Number>
        requires std::is_arithmetic_v<Number>
    [[nodiscard]] double CalculateFeeWithTax(Number baseAmount, Number taxPercent)
    {
        return static_cast<double>(baseAmount) * (1.0 + static_cast<double>(taxPercent) / 100.0);
    }
}