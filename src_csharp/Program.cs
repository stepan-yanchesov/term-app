using System;
using FleetList = System.Collections.Generic.List<Seaport.BaseShip>;

namespace Seaport
{
    class Program
    {
        static void Main(string[] args)
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            Port myPort = new Port("Морской Северный", 1, 16.0);
            myPort.OpenPort();

            FleetList fleet = new FleetList
            {
                new ContainerShip("Виктория", 400, 40, 20.0, myPort),
                new Tanker("Надежда", "Сырая нефть", 8000.0, 20000.0, true, myPort),
                new PilotBoat("Лоцман-1", 3, myPort)
            };

            Console.WriteLine("Раннее и позднее связывание");
            foreach (BaseShip ship in fleet)
            {
                Console.WriteLine($"[Раннее связывание  GetCategory()]: {ship.GetCategory()}");
                Console.WriteLine($"[Позднее связывание Describe()]:    {ship.Describe()}\n");
            }

            Console.WriteLine("Проверка типа");
            foreach (BaseShip ship in fleet)
            {
                if (ship is IInspectable inspectable)
                {
                    Console.WriteLine(inspectable.PerformInspection());
                }
                else
                {
                    IInspectable? asCheck = ship as IInspectable;
                    Console.WriteLine($"[Пропуск досмотра] Судно \"{ship.Name}\" не поддерживает IInspectable (asCheck == null: {asCheck == null}).");
                }
            }

            Console.WriteLine("\nКонфигурирование объекта");
            BaseShip targetShip = fleet[0];
            Console.WriteLine($"До смены тарифа:\n  {targetShip.Describe()}");
            targetShip.SetTariffPolicy(new EcoDiscountTariffPolicy(0.25));
            Console.WriteLine($"После смены тарифа:\n  {targetShip.Describe()}");

            Console.WriteLine("\nСортировка списка");
            fleet.Sort();
            foreach (BaseShip ship in fleet)
            {
                Console.WriteLine($"  Сбор {ship.CalculateFinalPortFee(),8:F2} у.е. -> {ship.Name}");
            }

            Console.WriteLine("\nИсключения");
            try
            {
                myPort.DockShipInPort(fleet[0]);
                Console.WriteLine("-> Попытка загрузить 50 000 т на контейнеровоз:");
                fleet[0].LoadCargo(50000.0, "Оборудование");
            }
            catch (CargoOverloadException ex)
            {
                Console.WriteLine($"[Перехвачено CargoOverloadException] Код #{ex.ErrorCode} | Судно: {ex.EntityName} | Перегруз: {ex.ExcessWeight} т | {ex.Message}");
            }
            catch (PortOperationException ex)
            {
                Console.WriteLine($"[Перехвачено PortOperationException] Код #{ex.ErrorCode} | {ex.Message}");
            }
            catch (Exception ex)
            {
                Console.WriteLine($"[Перехвачено Exception]: {ex.Message}");
            }
            finally
            {
                Console.WriteLine("[Finally] Освобождаем причал после завершения грузовой операции:");
                myPort.FreePortDock();
            }

            try
            {
                Console.WriteLine("-> Попытка загрузить груз на лоцманский катер:");
                fleet[2].LoadCargo(10.0, "Посылки");
            }
            catch (CargoOverloadException ex)
            {
                Console.WriteLine($"[Перехвачено CargoOverloadException]: {ex.Message}");
            }
            catch (PortOperationException ex)
            {
                Console.WriteLine($"[Перехвачено PortOperationException] Код #{ex.ErrorCode} | Судно: {ex.EntityName} | {ex.Message}");
            }
            finally
            {
                Console.WriteLine("[Finally] Проверка лоцманского катера завершена.");
            }
        }
    }
}