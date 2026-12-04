#pragma once

#include "BaseShip.hpp"

namespace seaport
{
    class PilotBoat final : public BaseShip
    {
    private:
        int m_pilotsOnBoard;

    public:
        PilotBoat(const std::string& name, double displacement, int pilotsOnBoard,
            std::shared_ptr<Port> port);
        PilotBoat(const PilotBoat& other);
        PilotBoat(const PilotBoat& other, ShallowCopyTag);
        PilotBoat(PilotBoat&& other) noexcept;

        ~PilotBoat() noexcept override;

        void LoadCargo(double weight, const std::string& type) override;
        void UnloadCargo(double weight) override;
        [[nodiscard]] double CalculatePortFee() const override;
        [[nodiscard]] std::unique_ptr<BaseShip> Clone() const override;
        [[nodiscard]] std::unique_ptr<BaseShip> ShallowClone() const override;

        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::string GetCategory() const;

        [[nodiscard]] int GetPilotsOnBoard() const { return m_pilotsOnBoard; }
    };
}