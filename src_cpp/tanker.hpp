#pragma once

#include "BaseShip.hpp"
#include "IInspectable.hpp"

namespace seaport
{
    class Tanker : public BaseShip, public IInspectable
    {
    private:
        double m_tankCapacity;
        bool m_hasDoubleHull;
        bool m_inspectionCleared;

    public:
        Tanker();
        Tanker(const std::string& name, double displacement, double cargoWeight,
            const std::string& liquidType, double tankCapacity, bool hasDoubleHull,
            std::shared_ptr<Port> port,
            std::unique_ptr<IPortTariffPolicy> tariffPolicy = std::make_unique<StandardTariffPolicy>());
        Tanker(const Tanker& other);
        Tanker(const Tanker& other, ShallowCopyTag);
        Tanker(Tanker&& other) noexcept;

        ~Tanker() noexcept override;

        Tanker& operator=(const Tanker& other);
        Tanker& operator=(Tanker&& other) noexcept;

        void LoadCargo(double weight, const std::string& type) override;
        void UnloadCargo(double weight) override;
        [[nodiscard]] double CalculatePortFee() const override;
        [[nodiscard]] std::unique_ptr<BaseShip> Clone() const override;
        [[nodiscard]] std::unique_ptr<BaseShip> ShallowClone() const override;

        [[nodiscard]] std::string Describe() const override;

        [[nodiscard]] std::string GetCategory() const;

        std::string PerformInspection() override;
        [[nodiscard]] bool IsInspectionPassed() const override { return m_inspectionCleared; }

        void PumpOutAll();

        [[nodiscard]] double GetTankCapacity() const { return m_tankCapacity; }
        [[nodiscard]] bool HasDoubleHull() const { return m_hasDoubleHull; }
    };
}