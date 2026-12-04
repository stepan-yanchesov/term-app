#include <iostream>
#include <memory>
#include <vector>

#include "BaseShip.hpp"
#include "ContainerShip.hpp"
#include "Dock.hpp"
#include "IInspectable.hpp"
#include "IPortTariffPolicy.hpp"
#include "PilotBoat.hpp"
#include "Port.hpp"
#include "PortOperationException.hpp"
#include "Tanker.hpp"

using namespace seaport;

int main()
{
    setlocale(LC_ALL, "Russian");

    auto spbPort = std::make_shared<Port>("Большой порт Санкт-Петербург", 1, 14.5);
    spbPort->OpenPort();

    std::vector<std::unique_ptr<BaseShip>> fleet;
    fleet.push_back(std::make_unique<ContainerShip>(
        "Балтийский Экспресс", 25000.0, 500, 100, spbPort, 24.0));
    fleet.push_back(std::make_unique<Tanker>(
        "Северный Поток", 60000.0, 30000.0, "Сырая нефть", 45000.0, true, spbPort));
    fleet.push_back(std::make_unique<PilotBoat>(
        "Лоцман-1", 120.0, 3, spbPort));

    std::cout << "Раннее и позднее связывание\n";
    for (const auto& ship : fleet)
    {
        std::cout << "[Раннее связывание  GetCategory()]: " << ship->GetCategory() << "\n";

        std::cout << "[Позднее связывание Describe()]:    " << ship->Describe() << "\n\n";
    }

    std::cout << "Проверка типа\n";
    for (const auto& ship : fleet)
    {
        if (auto* inspectable = dynamic_cast<IInspectable*>(ship.get()))
        {
            std::cout << inspectable->PerformInspection() << "\n";
        }
        else
        {
            std::cout << "[Пропуск досмотра] Судно \"" << ship->GetName()
                << "\" не реализует интерфейс IInspectable (служебный флот).\n";
        }
    }

    std::cout << "Конфигурирование объекта\n";
    BaseShip& targetShip = *fleet[0];
    std::cout << "До смены стратегии:\n  " << targetShip.Describe() << "\n";

    targetShip.SetTariffPolicy(std::make_unique<EcoDiscountTariffPolicy>(0.25));
    std::cout << "После смены стратегии:\n  " << targetShip.Describe() << "\n";

    std::cout << "Исключения\n";

    try
    {
        std::cout << "-> Попытка загрузить 50 000 т на контейнеровоз:\n";
        fleet[0]->LoadCargo(50000.0, "Тяжёлое оборудование");
    }
    catch (const CargoOverloadException& ex)
    {
        std::cout << "[Перехвачено CargoOverloadException] Код #" << ex.GetErrorCode()
            << " | Судно: " << ex.GetEntityName()
            << " | Превышение веса: " << ex.GetExcessWeight() << " т"
            << " | Причина: " << ex.what() << "\n";
    }
    catch (const PortOperationException& ex)
    {
        std::cout << "[Перехвачено PortOperationException] Код #" << ex.GetErrorCode()
            << " | Причина: " << ex.what() << "\n";
    }
    catch (const std::exception& ex)
    {
        std::cout << "[Перехвачено std::exception]: " << ex.what() << "\n";
    }

    try
    {
        std::cout << "\n-> Попытка загрузить груз на лоцманский катер:\n";
        fleet[2]->LoadCargo(10.0, "Посылки");
    }
    catch (const CargoOverloadException& ex)
    {
        std::cout << "[Перехвачено CargoOverloadException]: " << ex.what() << "\n";
    }
    catch (const PortOperationException& ex)
    {
        std::cout << "[Перехвачено PortOperationException] Код #" << ex.GetErrorCode()
            << " | Судно: " << ex.GetEntityName()
            << " | Причина: " << ex.what() << "\n";
    }
    catch (const std::exception& ex)
    {
        std::cout << "[Перехвачено std::exception]: " << ex.what() << "\n";
    }

    std::cout << "\nЗАВЕРШЕНИЕ ПРОГРАММЫ\n";
    return 0;
}