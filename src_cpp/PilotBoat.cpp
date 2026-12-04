#include "PilotBoat.hpp"
#include <iostream>
#include <sstream>
#include <utility>

namespace seaport
{
    PilotBoat::PilotBoat(const std::string& name, double displacement, int pilotsOnBoard,
        std::shared_ptr<Port> port)
        : BaseShip(name, displacement, 0.0, "Служебный рейс (без груза)", std::move(port)),
        m_pilotsOnBoard(pilotsOnBoard > 0 ? pilotsOnBoard : 1)
    {
        std::cout << "[PilotBoat] Конструктор лоцманского катера: " << m_name
            << " (лоцманов: " << m_pilotsOnBoard << ")\n";
    }

    PilotBoat::PilotBoat(const PilotBoat& other)
        : BaseShip(other),
        m_pilotsOnBoard(other.m_pilotsOnBoard)
    {
    }

    PilotBoat::PilotBoat(const PilotBoat& other, ShallowCopyTag tag)
        : BaseShip(other, tag),
        m_pilotsOnBoard(other.m_pilotsOnBoard)
    {
    }

    PilotBoat::PilotBoat(PilotBoat&& other) noexcept
        : BaseShip(std::move(other)),
        m_pilotsOnBoard(other.m_pilotsOnBoard)
    {
        other.m_pilotsOnBoard = 0;
    }

    PilotBoat::~PilotBoat() noexcept
    {
        std::cout << "[PilotBoat] Деструктор: " << m_name << " (ID: " << m_id << ")\n";
    }

    void PilotBoat::LoadCargo(double, const std::string&)
    {
        throw PortOperationException("Лоцманский катер не предназначен для перевозки коммерческих грузов!", m_name, 401);
    }

    void PilotBoat::UnloadCargo(double)
    {
        throw PortOperationException("На лоцманском катере отсутствует грузовой трюм!", m_name, 402);
    }

    double PilotBoat::CalculatePortFee() const
    {
        return 150.0;
    }

    std::unique_ptr<BaseShip> PilotBoat::Clone() const
    {
        return std::make_unique<PilotBoat>(*this);
    }

    std::unique_ptr<BaseShip> PilotBoat::ShallowClone() const
    {
        return std::make_unique<PilotBoat>(*this, ShallowCopyTag{});
    }

    std::string PilotBoat::Describe() const
    {
        std::ostringstream oss;
        oss << FormatHeader() << " [Тип: Лоцманский катер]"
            << " | Лоцманов на борту: " << m_pilotsOnBoard
            << " | Сбор: " << CalculateFinalPortFee() << " у.е.";
        return oss.str();
    }

    std::string PilotBoat::GetCategory() const
    {
        return "Служебный лоцманский катер (PilotBoat)";
    }
}