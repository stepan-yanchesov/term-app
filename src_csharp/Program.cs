using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;

namespace Seaport
{
    internal class Program
    {
        private static void Main()
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            Port spbPort = new("Большой порт Санкт-Петербург", 1, 14.5);
            spbPort.OpenPort();

            FleetRegistry<BaseShip> fleet = new("Реестр порта Санкт-Петербург", heavyCargoThreshold: 2000.0);
            fleet.AddShip(new ContainerShip("Балтийский Экспресс", 500, 120, 24.0, spbPort));
            fleet.AddShip(new Tanker("Северный Поток", "Сырая нефть", 45000.0, 60000.0, true, spbPort,
                new EcoDiscountTariffPolicy(0.20)));
            fleet.AddShip(new PilotBoat("Лоцман-1", 3, spbPort));
            fleet.AddShip(new ContainerShip("Нева-Карго", 300, 40, 20.0, spbPort));

            Console.WriteLine("Исходный реестр судов");
            fleet.PrintAll();

            Console.WriteLine("\nСортировка по портовому сбору");
            foreach (BaseShip ship in fleet.GetSortedByPortFee())
            {
                Console.WriteLine($"  {ship.Name}: {ship.CalculateFinalPortFee():F2} у.е.");
            }

            BaseShip? minShip = fleet.FindMinFeeShip();
            BaseShip? maxShip = fleet.FindMaxFeeShip();
            Console.WriteLine($"Минимальный сбор (MinBy): {minShip?.Name} -> {minShip?.CalculateFinalPortFee():F2} у.е.");
            Console.WriteLine($"Максимальный сбор (MaxBy): {maxShip?.Name} -> {maxShip?.CalculateFinalPortFee():F2} у.е.");

            BaseShip? bigTanker = fleet.FindFirst(s => s.CargoWeight > 10000.0);
            Console.WriteLine($"Крупнотоннажное судно > 10000 т (FirstOrDefault): {bigTanker?.Name}");
            Console.WriteLine($"Есть ли порожние суда (Any): {(fleet.HasAnyEmptyShip() ? "Да" : "Нет")}");
            Console.WriteLine($"Судов с грузом >= 2000 т (захват поля _heavyCargoThreshold): {fleet.CountHeavyCargoShips()}");

            LinkedList<string> mooringQueue = new(new[] { "Балтийский Экспресс", "Северный Поток", "Нева-Карго" });
            LinkedListNode<string>? node = mooringQueue.Find("Северный Поток");
            if (node != null)
            {
                mooringQueue.Remove(node);
            }

            Dictionary<string, PortFee> feeLedger = fleet.GetAll()
                .ToDictionary(s => s.Name, s => new PortFee(s.CalculateFinalPortFee()));

            Console.WriteLine("\nВедомость сборов (Dictionary<string, PortFee>)");
            foreach (var (shipName, fee) in feeLedger)
            {
                Console.WriteLine($"  {shipName}: {fee}");
            }

            List<PortFee> allFees = fleet.GetAll()
                .Select(s => new PortFee(s.CalculateFinalPortFee()))
                .ToList();

            List<PortFee> feesBackup = allFees.ToList();
            List<PortFee> highFees = allFees.Where(f => f.Amount > 10000.0).ToList();

            Console.WriteLine("\nПодсчёт через ReadOnlySpan");
            ReadOnlySpan<PortFee> allFeesSpan = CollectionsMarshal.AsSpan(allFees);
            Console.WriteLine($"Сумма всех сборов (весь List через Span): {PortAnalytics.SumFees(allFeesSpan)}");
            Console.WriteLine($"Сумма первых двух сборов (срез Slice(0, 2)): {PortAnalytics.SumFees(allFeesSpan.Slice(0, 2))}");
            Console.WriteLine($"Сумма ставок лоцмана по всем зонам (массив): {PortAnalytics.SumFees(PortAnalytics.ZonePilotageRates)}");

            Console.WriteLine("\nСуда с грузом > 1000 т");
            IEnumerable<string> heavyCargoLabels = fleet.GetAll()
                .Where(s => s.CargoWeight > 1000.0)
                .Select(s => $"{s.Name} ({s.CargoType}, {s.CargoWeight} т)");

            foreach (string label in heavyCargoLabels)
            {
                Console.WriteLine($"  -> {label}");
            }

            Console.WriteLine("\nЗахват переменной в лямбда-выражении");
            double feeLimit = 10000.0;
            Func<PortFee, bool> isAboveLimit = f => f.Amount > feeLimit;
            Console.WriteLine($"При feeLimit = 10000: сборов выше порога = {allFees.Count(isAboveLimit)}");

            feeLimit = 30000.0;
            Console.WriteLine($"При feeLimit = 30000: сборов выше порога = {allFees.Count(isAboveLimit)} (лямбда увидела новое значение)");

            Console.WriteLine("\nРасчёты по сборам");
            List<FeeSettlement> settlements = new()
            {
                new CashSettlement(new PortFee(150.0)),
                new BankTransferSettlement(new PortFee(29600.0), "ПП-2026-884"),
                new EcoGrantExemption("Зелёная Балтика")
            };

            foreach (FeeSettlement settlement in settlements)
            {
                string message = settlement switch
                {
                    CashSettlement(var amount) => $"Оплата наличными в кассу порта: {amount}",
                    BankTransferSettlement(var amount, var order) => $"Безналичный перевод ({order}): {amount}",
                    EcoGrantExemption(var program) => $"Освобождение от сбора по программе: \"{program}\"",
                    _ => "Неизвестный тип расчёта"
                };
                Console.WriteLine($"  {message}");
            }

            PortFee paidTotal = settlements
                .Select(s => s switch
                {
                    CashSettlement c => c.Amount,
                    BankTransferSettlement b => b.Amount,
                    _ => new PortFee(0.0)
                })
                .Aggregate(new PortFee(0.0), (acc, next) => acc + next);

            Console.WriteLine($"Итого поступило средств: {paidTotal}");

            static void PrintCollection<TItem>(IEnumerable<TItem> items, string header)
            {
                Console.WriteLine($"{header}: [ {string.Join("; ", items)} ]");
            }

            Console.WriteLine("\nВывод разных коллекций");
            PrintCollection(mooringQueue, "Очередь на швартовку (LinkedList)");
            PrintCollection(PortAnalytics.ZonePilotageRates, "Ставки лоцмана (Массив)");
            PrintCollection(highFees, "Крупные сборы (List)");

            Console.WriteLine("\nДелегат Func<> в поле");
            DynamicTariffCalculator calc = new(raw => new PortFee(raw));
            Console.WriteLine($"Обычный расчёт от 10000: {calc.Calculate(10000.0)}");

            calc.SetTariffRule(raw => new PortFee(raw * 0.7));
            Console.WriteLine($"После смены лямбды (ночной тариф -30%): {calc.Calculate(10000.0)}");

            int removed = fleet.RemoveShipsByCondition(s => s is PilotBoat);
            Console.WriteLine($"\nУдалено служебных катеров (RemoveAll): {removed}. Осталось судов: {fleet.Count}");
            fleet.PrintSummaryWithTag("ИТОГ");
        }
    }
}