#include <algorithm>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <string>
#include <vector>

#include "BaseShip.hpp"
#include "containership.hpp"
#include "FleetRegistry.hpp"
#include "IPortTariffPolicy.hpp"
#include "PilotBoat.hpp"
#include "Port.hpp"
#include "PortAnalytics.hpp"
#include "tanker.hpp"

using namespace seaport;

int main()
{
    setlocale(LC_ALL, "Russian");

    auto spbPort = std::make_shared<Port>("Большой порт Санкт-Петербург", 1, 14.5);
    spbPort->OpenPort();

    FleetRegistry<BaseShip> fleet("Реестр порта Санкт-Петербург", 20000.0);
    fleet.AddShip(std::make_unique<ContainerShip>("Балтийский Экспресс", 25000.0, 500, 120, spbPort, 24.0));
    fleet.AddShip(std::make_unique<Tanker>("Северный Поток", 60000.0, 30000.0, "Сырая нефть", 45000.0, true, spbPort,
        std::make_unique<EcoDiscountTariffPolicy>(0.20)));
    fleet.AddShip(std::make_unique<PilotBoat>("Лоцман-1", 120.0, 3, spbPort));
    fleet.AddShip(std::make_unique<ContainerShip>("Нева-Карго", 18000.0, 300, 40, spbPort, 20.0));

    fleet[3].Depart();

    std::cout << "\nИсходный реестр судов (std::vector<std::unique_ptr<BaseShip>>)\n";
    fleet.PrintAll();

    fleet.SortByPortFee();
    std::cout << "\nПосле сортировки по портовому сбору\n";
    fleet.PrintAll();

    if (const auto* minShip = fleet.FindMinFeeShip())
    {
        std::cout << "Минимальный сбор (min_element): " << minShip->GetName()
            << " -> " << minShip->CalculateFinalPortFee() << " у.е.\n";
    }
    if (const auto* maxShip = fleet.FindMaxFeeShip())
    {
        std::cout << "Максимальный сбор (max_element): " << maxShip->GetName()
            << " -> " << maxShip->CalculateFinalPortFee() << " у.е.\n";
    }

    if (const auto* bigTanker = fleet.FindFirst([](const BaseShip& s) { return s.GetDisplacement() > 50000.0; }))
    {
        std::cout << "Найдено крупнотоннажное судно (find_if): " << bigTanker->GetName() << "\n";
    }

    std::cout << "Есть ли суда в море (any_of): " << (fleet.HasAnyShipAtSea() ? "Да" : "Нет") << "\n";
    std::cout << "Крупных судов >= 20000 т: " << fleet.CountHeavyShips() << "\n";

    std::list<std::string> mooringQueue{ "Балтийский Экспресс", "Северный Поток", "Нева-Карго" };
    auto queueIt = std::ranges::find(mooringQueue, std::string{ "Северный Поток" });
    if (queueIt != mooringQueue.end())
    {
        mooringQueue.erase(queueIt);
    }
    std::erase(mooringQueue, std::string{ "Нева-Карго" });

    std::map<std::string, PortFee> feeLedger;
    auto view = fleet.GetView();
    for (const BaseShip* ship : view)
    {
        feeLedger[ship->GetName()] = PortFee{ ship->CalculateFinalPortFee() };
    }

    std::cout << "\nВедомость сборов по алфавиту (std::map)\n";
    for (const auto& [shipName, fee] : feeLedger)
    {
        std::cout << "  " << shipName << ": " << fee << "\n";
    }

    std::vector<PortFee> allFees;
    std::ranges::transform(view, std::back_inserter(allFees), [](const BaseShip* s)
        {
            return PortFee{ s->CalculateFinalPortFee() };
        });

    std::vector<PortFee> feesBackup;
    std::ranges::copy(allFees, std::back_inserter(feesBackup));

    std::vector<PortFee> highFees;
    std::ranges::copy_if(allFees, std::back_inserter(highFees), [](const PortFee& f)
        {
            return f.amount > 10000.0;
        });

    std::cout << "\nПодсчёт через std::span\n";
    std::cout << "Сумма всех сборов (весь std::vector): " << SumFees(allFees) << "\n";
    std::cout << "Сумма первых двух сборов (срез span.first(2)): " << SumFees(std::span{ allFees }.first(2)) << "\n";
    std::cout << "Сумма ставок лоцмана по всем зонам (std::array): " << SumFees(ZONE_PILOTAGE_RATES) << "\n";

    std::cout << "\nСуда в порту с грузом > 1000 т (std::views)\n";
    auto heavyInPortNames = view
        | std::views::filter([](const BaseShip* s) { return !s->IsAtSea() && s->GetCargoWeight() > 1000.0; })
        | std::views::transform([](const BaseShip* s) { return s->GetName() + " (" + s->GetCargoType() + ")"; });

    for (const auto& label : heavyInPortNames)
    {
        std::cout << "  -> " << label << "\n";
    }

    std::cout << "\nЗахват переменных по значению и по ссылке\n";
    double feeLimit = 10000.0;
    auto countAboveByVal = [feeLimit](const PortFee& f) { return f.amount > feeLimit; };
    auto countAboveByRef = [&feeLimit](const PortFee& f) { return f.amount > feeLimit; };

    feeLimit = 50000.0;
    std::cout << "Порог изменился с 10000 на 50000:\n";
    std::cout << "  Захват по значению [feeLimit] (видит 10000): " << std::ranges::count_if(allFees, countAboveByVal) << "\n";
    std::cout << "  Захват по ссылке   [&feeLimit] (видит 50000): " << std::ranges::count_if(allFees, countAboveByRef) << "\n";

    std::cout << "\nРасчёты по сборам\n";
    std::vector<FeeSettlement> settlements{
        CashSettlement{ PortFee{ 150.0 } },
        BankTransferSettlement{ PortFee{ 38200.0 }, "ПП-2026-884" },
        EcoGrantExemption{ "Зелёная Балтика" }
    };

    for (const auto& settlement : settlements)
    {
        std::visit(Overloaded{
            [](const CashSettlement& cash) {
                std::cout << "  Оплата наличными в кассу порта: " << cash.amount << "\n";
            },
            [](const BankTransferSettlement& bank) {
                std::cout << "  Безналичный перевод (" << bank.paymentOrderNumber << "): " << bank.amount << "\n";
            },
            [](const EcoGrantExemption& grant) {
                std::cout << "  Освобождение от сбора по программе: \"" << grant.programName << "\"\n";
            }
            }, settlement);
    }

    PortFee paidTotal{};
    auto accumulatePaid = [&paidTotal](const auto& item)
        {
            if constexpr (requires { item.amount; })
            {
                paidTotal += item.amount;
            }
        };
    for (const auto& settlement : settlements)
    {
        std::visit(accumulatePaid, settlement);
    }
    std::cout << "Итого поступило средств: " << paidTotal << "\n";

    auto printContainer = [](const auto& container, std::string_view header)
        {
            std::cout << header << ": [ ";
            for (const auto& elem : container)
            {
                std::cout << elem << "; ";
            }
            std::cout << "]\n";
        };

    std::cout << "\nОбобщённая лямбда для разных контейнеров\n";
    printContainer(mooringQueue, "Очередь на швартовку (std::list)");
    printContainer(ZONE_PILOTAGE_RATES, "Ставки лоцмана (std::array)");
    printContainer(highFees, "Крупные сборы (std::vector)");

    std::cout << "\nstd::function в поле\n";
    DynamicTariffCalculator calc([](double raw) { return PortFee{ raw }; });
    std::cout << "Обычный расчёт от 10000: " << calc.Calculate(10000.0) << "\n";

    calc.SetTariffRule([](double raw) { return PortFee{ raw * 0.7 }; });
    std::cout << "После смены лямбды (ночной тариф -30%): " << calc.Calculate(10000.0) << "\n";

    std::size_t removedCount = fleet.RemoveShipsAtSea();
    std::cout << "\nУдалено судов, ушедших в рейс (std::erase_if): " << removedCount
        << ". Осталось в порту: " << fleet.Count() << "\n";

    return 0;
}