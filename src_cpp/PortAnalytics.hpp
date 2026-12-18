#pragma once

#include <array>
#include <iostream>
#include <numeric>
#include <span>
#include <string>
#include <variant>
#include "IPortTariffPolicy.hpp"

namespace seaport
{
    enum class HarborZone : std::size_t
    {
        InnerHarbor = 0,
        MainChannel = 1,
        OuterRoads = 2
    };

    inline const std::array<PortFee, 3> ZONE_PILOTAGE_RATES{
        PortFee{ 300.0 },
        PortFee{ 550.0 },
        PortFee{ 900.0 }
    };

    [[nodiscard]] inline PortFee GetPilotageRate(HarborZone zone)
    {
        return ZONE_PILOTAGE_RATES[static_cast<std::size_t>(zone)];
    }

    [[nodiscard]] inline PortFee SumFees(std::span<const PortFee> fees)
    {
        PortFee total{};
        for (const PortFee& fee : fees)
        {
            total += fee;
        }
        return total;
    }

    struct CashSettlement
    {
        PortFee amount{};
    };

    struct BankTransferSettlement
    {
        PortFee amount{};
        std::string paymentOrderNumber{};
    };

    struct EcoGrantExemption
    {
        std::string programName{};
    };

    using FeeSettlement = std::variant<CashSettlement, BankTransferSettlement, EcoGrantExemption>;

    template <typename... Handlers>
    struct Overloaded : Handlers...
    {
        using Handlers::operator()...;
    };
}