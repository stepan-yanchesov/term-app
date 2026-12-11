#include <algorithm>
#include <iostream>
#include <iterator>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "BaseShip.hpp"
#include "ContainerShip.hpp"
#include "Dock.hpp"
#include "FleetRegistry.hpp"
#include "IPortTariffPolicy.hpp"
#include "PilotBoat.hpp"
#include "Port.hpp"
#include "Tanker.hpp"

using namespace seaport;

int main()
{
    setlocale(LC_ALL, "Russian");

    auto spbPort = std::make_shared<Port>("Большой порт Санкт-Петербург", 1, 14.5);
    spbPort->OpenPort();

    std::cout << "Обобщённый класс\n";
    FleetRegistry<BaseShip> generalFleet("Общий флот порта Санкт-Петербург");

    generalFleet.AddShip(std::make_unique<ContainerShip>(
        "Балтийский Экспресс", 25000.0, 500, 120, spbPort, 24.0));
    generalFleet.AddShip(std::make_unique<Tanker>(
        "Северный Поток", 60000.0, 30000.0, "Сырая нефть", 45000.0, true, spbPort,
        std::make_unique<EcoDiscountTariffPolicy>(0.20)));
    generalFleet.AddShip(std::make_unique<PilotBoat>(
        "Лоцман-1", 120.0, 3, spbPort));
    generalFleet.AddShip(std::make_unique<ContainerShip>(
        "Нева-Карго", 18000.0, 300, 40, spbPort, 20.0));

    generalFleet.PrintAll();

    FleetRegistry<Tanker> tankerRegistry("Реестр наливного флота");
    tankerRegistry.AddShip(std::make_unique<Tanker>(
        "Арктика-СПГ", 75000.0, 50000.0, "СПГ", 60000.0, true, spbPort));
    tankerRegistry.AddShip(std::make_unique<Tanker>(
        "Каспий-Ойл", 22000.0, 15000.0, "Мазут", 18000.0, false, spbPort));

    std::cout << "\n";
    tankerRegistry.PrintAll();

    std::cout << "Перегрузка операторов\n";
    std::cout << "Судно: " << generalFleet[0] << "\n";
    std::cout << "Судно: " << generalFleet[2] << "\n";

    if (generalFleet[2] < generalFleet[0])
    {
        std::cout << "-> Сбор судна \"" << generalFleet[2].GetName()
            << "\" меньше, чем у \"" << generalFleet[0].GetName() << "\".\n";
    }

    ContainerShip copyForCompare("Балтийский Экспресс", 25000.0, 500, 120, spbPort, 24.0);
    std::cout << "generalFleet[0] == copyForCompare: "
        << (generalFleet[0] == copyForCompare ? "Равны (true)" : "Не равны (false)") << "\n";
    std::cout << "generalFleet[0] != generalFleet[1]: "
        << (generalFleet[0] != generalFleet[1] ? "Различны (true)" : "Одинаковы (false)") << "\n";

    std::cout << "Алгоритмы STL без ручных циклов\n";
    generalFleet.SortByPortFee();
    std::cout << "--- После сортировки по возрастанию портового сбора (std::sort) ---\n";
    generalFleet.PrintAll();

    std::vector<const BaseShip*> fleetView = generalFleet.GetView();

    const BaseShip* heaviestShip = FindMaxByMetric(
        fleetView,
        [](const BaseShip& s) { return s.GetDisplacement(); });

    if (heaviestShip)
    {
        std::cout << "\n[Шаблонная функция FindMaxByMetric] Самое крупное судно по водоизмещению: "
            << heaviestShip->GetName() << " (" << heaviestShip->GetDisplacement() << " т)\n";
    }

    std::vector<const BaseShip*> heavyCargoShips;
    std::copy_if(
        fleetView.begin(),
        fleetView.end(),
        std::back_inserter(heavyCargoShips),
        [](const BaseShip* s) { return s->GetCargoWeight() > 1000.0; });

    std::cout << "\n--- Фильтрация (std::copy_if): суда с весом груза > 1000 т (найдено: "
        << heavyCargoShips.size() << ") ---\n";

    std::vector<std::string> cargoSummaries;
    std::transform(
        heavyCargoShips.begin(),
        heavyCargoShips.end(),
        std::back_inserter(cargoSummaries),
        [](const BaseShip* s)
        {
            return s->GetName() + " [" + s->GetCargoType() + ": "
                + std::to_string(static_cast<int>(s->GetCargoWeight())) + " т]";
        });

    std::for_each(
        cargoSummaries.begin(),
        cargoSummaries.end(),
        [](const std::string& line) { std::cout << "  -> " << line << "\n"; });

    auto shipsInPortCount = std::count_if(
        fleetView.begin(),
        fleetView.end(),
        [](const BaseShip* s) { return !s->IsAtSea(); });

    std::cout << "\nКоличество судов в порту (std::count_if): " << shipsInPortCount << "\n";
    std::cout << "Суммарный портовый сбор всего реестра (std::accumulate): "
        << generalFleet.CalculateTotalRegistryFee() << " у.е.\n";

    const BaseShip* foundShip = generalFleet.FindFirst(
        [](const BaseShip& s) { return s.GetName() == "Нева-Карго"; });
    if (foundShip)
    {
        std::cout << "Найдено через std::find_if: " << foundShip->GetName()
            << " (ID #" << foundShip->GetId() << ")\n";
    }

    std::cout << "Ассоциативный контейнер\n";
    std::unordered_map<std::string, const BaseShip*> registryIndex = {
        { "RU-LED-001", &generalFleet[0] },
        { "RU-LED-002", &generalFleet[1] },
        { "RU-LED-003", &generalFleet[2] },
        { "RU-LED-004", &generalFleet[3] }
    };

    std::string searchRegCode = "RU-LED-003";
    auto mapIt = registryIndex.find(searchRegCode);
    if (mapIt != registryIndex.end())
    {
        std::cout << "Быстрый поиск по ключу \"" << searchRegCode << "\" в unordered_map:\n  "
            << *(mapIt->second) << "\n";
    }
    else
    {
        std::cout << "Судно с кодом \"" << searchRegCode << "\" не найдено в картотеке.\n";
    }

    std::cout << "ЗАВЕРШЕНИЕ ПРОГРАММЫ\n";
    return 0;
}