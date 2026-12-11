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

            Console.WriteLine($"\nКоличество контейнеровозов в реестре (LINQ Count): {containerShipsCount}");
            Console.WriteLine($"Суммарный сбор всего реестра (LINQ Sum): {generalFleet.CalculateTotalRegistryFee():F2} у.е.");
            if (foundShip != null)
            {
                Console.WriteLine($"Найдено через LINQ FirstOrDefault: {foundShip.Name} (ID #{foundShip.Id})");
            }

            Console.WriteLine("Ассоциативный контейнер");
            Dictionary<string, BaseShip> registryIndex = new Dictionary<string, BaseShip>
            {
                { "RU-LED-001", generalFleet[0] },
                { "RU-LED-002", generalFleet[1] },
                { "RU-LED-003", generalFleet[2] },
                { "RU-LED-004", generalFleet[3] }
            };

            string searchCode = "RU-LED-002";
            if (registryIndex.TryGetValue(searchCode, out BaseShip? shipByCode))
            {
                Console.WriteLine($"Быстрый поиск по ключу \"{searchCode}\" в Dictionary:\n  {shipByCode.Describe()}");
            }
            else
            {
                Console.WriteLine($"Судно с кодом \"{searchCode}\" не найдено.");
            }
        }
    }
}