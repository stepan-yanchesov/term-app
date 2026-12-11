using System;
using System.Collections.Generic;
using System.Linq;

namespace Seaport
{
    class Program
    {
        static void Main(string[] args)
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            Port spbPort = new Port("Большой порт Санкт-Петербург", 1, 14.5);
            spbPort.OpenPort();

            Console.WriteLine("Обобщённый класс");
            FleetRegistry<BaseShip> generalFleet = new FleetRegistry<BaseShip>("Общий флот порта Санкт-Петербург");
            generalFleet.AddShip(new ContainerShip("Балтийский Экспресс", 500, 120, 24.0, spbPort));
            generalFleet.AddShip(new Tanker("Северный Поток", "Сырая нефть", 30000.0, 45000.0, true, spbPort, new EcoDiscountTariffPolicy(0.20)));
            generalFleet.AddShip(new PilotBoat("Лоцман-1", 3, spbPort));
            generalFleet.AddShip(new ContainerShip("Нева-Карго", 300, 40, 20.0, spbPort));

            generalFleet.PrintAll();

            FleetRegistry<Tanker> tankerRegistry = new FleetRegistry<Tanker>("Реестр наливного флота");
            tankerRegistry.AddShip(new Tanker("Арктика-СПГ", "СПГ", 50000.0, 60000.0, true, spbPort));
            tankerRegistry.AddShip(new Tanker("Каспий-Ойл", "Мазут", 15000.0, 18000.0, false, spbPort));

            Console.WriteLine();
            tankerRegistry.PrintAll();

            Console.WriteLine("Перегрузка операторов");
            Console.WriteLine($"Судно: {generalFleet[0].Describe()}");
            Console.WriteLine($"Судно: {generalFleet[2].Describe()}");

            if (generalFleet[2] < generalFleet[0])
            {
                Console.WriteLine($"-> Сбор судна \"{generalFleet[2].Name}\" меньше, чем у \"{generalFleet[0].Name}\".");
            }

            ContainerShip sameShip = new ContainerShip("Балтийский Экспресс", 500, 120, 24.0, spbPort);
            Console.WriteLine($"generalFleet[0] == sameShip: {generalFleet[0] == sameShip}");
            Console.WriteLine($"generalFleet[0] != generalFleet[1]: {generalFleet[0] != generalFleet[1]}");

            Console.WriteLine("Запросы LINQ без ручных циклов");
            IReadOnlyList<BaseShip> allShips = generalFleet.GetAll();

            BaseShip? heaviestShip = FleetAnalytics.FindMaxByMetric(allShips, s => s.CargoWeight);
            if (heaviestShip != null)
            {
                Console.WriteLine($"[Обобщённый метод FindMaxByMetric] Самое гружёное судно: {heaviestShip.Name} ({heaviestShip.CargoWeight} т)");
            }

            List<string> heavyCargoCards = allShips
                .Where(s => s.CargoWeight > 1000.0)
                .OrderByDescending(s => s.CalculateFinalPortFee())
                .Select(s => $"{s.Name} [{s.CargoType}: {s.CargoWeight} т] -> Сбор: {s.CalculateFinalPortFee():F2} у.е.")
                .ToList();

            Console.WriteLine("\n--- Гружёные суда (> 1000 т), отсортированные по убыванию сбора (Where -> OrderByDescending -> Select) ---");
            heavyCargoCards.ForEach(card => Console.WriteLine($"  -> {card}"));

            int containerShipsCount = allShips.Count(s => s is ContainerShip);
            BaseShip? foundShip = allShips.FirstOrDefault(s => s.Name == "Нева-Карго");

            Console.WriteLine("Обобщённые методы для чисел");
            PortFee fee1 = new PortFee(generalFleet[0].CalculateFinalPortFee());
            PortFee fee2 = new PortFee(generalFleet[1].CalculateFinalPortFee());
            PortFee totalFee = fee1 + fee2;
            totalFee += new PortFee(150.0);
            Console.WriteLine($"Суммарный сбор через + и +=: {totalFee}");

            Console.WriteLine($"Расчёт с налогом (int): {FleetAnalytics.CalculateFeeWithTax(1000, 20):F2} у.е.");
            Console.WriteLine($"Расчёт с налогом (double): {FleetAnalytics.CalculateFeeWithTax(40500.5, 13.5):F2} у.е.");

            generalFleet.PrintSummaryWithTag("ОТЧЁТ-2026");
            tankerRegistry.PrintSummaryWithTag(42);
        }
    }
}