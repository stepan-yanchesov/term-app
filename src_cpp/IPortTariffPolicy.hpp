#pragma once

#include <compare>
#include <functional>
#include <memory>
#include <ostream>
#include <string>

namespace seaport
{
    struct PortFee
    {
        double amount{ 0.0 };

        PortFee() = default;
        explicit PortFee(double val) : amount(val) {}

        PortFee& operator+=(const PortFee& other)
        {
            amount += other.amount;
            return *this;
        }

        friend PortFee operator+(PortFee lhs, const PortFee& rhs)
        {
            lhs += rhs;
            return lhs;
        }

        friend PortFee operator*(PortFee lhs, double factor)
        {
            lhs.amount *= factor;
            return lhs;
        }

        auto operator<=>(const PortFee&) const = default;

        friend std::ostream& operator<<(std::ostream& os, const PortFee& fee)
        {
            os << fee.amount << " у.е.";
            return os;
        }
    };

    class DynamicTariffCalculator
    {
    private:
        std::function<PortFee(double)> m_tariffRule{};

    public:
        explicit DynamicTariffCalculator(std::function<PortFee(double)> rule)
            : m_tariffRule(std::move(rule))
        {
        }

        void SetTariffRule(std::function<PortFee(double)> rule)
        {
            m_tariffRule = std::move(rule);
        }

        [[nodiscard]] PortFee Calculate(double baseFee) const
        {
            return m_tariffRule(baseFee);
        }
    };

    class IPortTariffPolicy
    {
    public:
        virtual ~IPortTariffPolicy() = default;

        [[nodiscard]] virtual double ApplyTariff(double rawFee) const = 0;
        [[nodiscard]] virtual std::string GetPolicyName() const = 0;
        [[nodiscard]] virtual std::unique_ptr<IPortTariffPolicy> ClonePolicy() const = 0;
    };

    class StandardTariffPolicy final : public IPortTariffPolicy
    {
    public:
        [[nodiscard]] double ApplyTariff(double rawFee) const override
        {
            return rawFee;
        }

        [[nodiscard]] std::string GetPolicyName() const override
        {
            return "Стандартный портовый тариф (100%)";
        }

        [[nodiscard]] std::unique_ptr<IPortTariffPolicy> ClonePolicy() const override
        {
            return std::make_unique<StandardTariffPolicy>();
        }
    };

    class EcoDiscountTariffPolicy final : public IPortTariffPolicy
    {
    private:
        double m_discountRate;

    public:
        explicit EcoDiscountTariffPolicy(double discountRate = 0.25)
            : m_discountRate(discountRate)
        {
        }

        [[nodiscard]] double ApplyTariff(double rawFee) const override
        {
            return rawFee * (1.0 - m_discountRate);
        }

        [[nodiscard]] std::string GetPolicyName() const override
        {
            return "Льготный эко-тариф (скидка " + std::to_string(static_cast<int>(m_discountRate * 100)) + "%)";
        }

        [[nodiscard]] std::unique_ptr<IPortTariffPolicy> ClonePolicy() const override
        {
            return std::make_unique<EcoDiscountTariffPolicy>(m_discountRate);
        }
    };
}