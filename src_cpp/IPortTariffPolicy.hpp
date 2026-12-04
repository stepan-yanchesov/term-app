#pragma once

#include <memory>
#include <string>

namespace seaport
{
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