using System;
using System.Collections.Generic;
using System.Linq;

namespace Seaport
{
    public class FleetRegistry<T> where T : BaseShip
    {
        private readonly string _registryTitle;
        private readonly List<T> _ships = new List<T>();

        public FleetRegistry(string registryTitle)
        {
            _registryTitle = registryTitle;
        }

        public string Title => _registryTitle;
        public int Count => _ships.Count;

        public T this[int index]
        {
            get
            {
                if (index < 0 || index >= _ships.Count)
                {
                    throw new IndexOutOfRangeException("Индекс судна выходит за границы реестра!");
                }
                return _ships[index];
            }
        }

        public void AddShip(T ship)
        {
            if (ship == null)
            {
                throw new PortOperationException("Нельзя добавить null в реестр судов!", _registryTitle, 501);
            }
            _ships.Add(ship);
        }

        public IReadOnlyList<T> GetAll() => _ships.AsReadOnly();

        public double CalculateTotalRegistryFee()
        {
            return _ships.Sum(s => s.CalculateFinalPortFee());
        }

        public void PrintAll()
        {
            Console.WriteLine($"=== Реестр: {_registryTitle} (единиц флота: {_ships.Count}) ===");
            _ships.ForEach(ship => Console.WriteLine($"  * {ship.Describe()}"));
        }
    }

     public void PrintSummaryWithTag<TTag>(TTag tag)
        {
            Console.WriteLine($"[{tag}] Реестр \"{_registryTitle}\" | Количество судов: {_ships.Count} | Общий сбор: {CalculateTotalRegistryFee():F2} у.е.");
        }

    public static class FleetAnalytics
    {
        public static T? FindMaxByMetric<T>(IEnumerable<T> ships, Func<T, double> metricSelector)
            where T : BaseShip
        {
            return ships.OrderByDescending(metricSelector).FirstOrDefault();
        }

        public static double CalculateFeeWithTax<TNumber>(TNumber baseAmount, TNumber taxPercent)
            where TNumber : struct, IConvertible
        {
            double amount = Convert.ToDouble(baseAmount);
            double percent = Convert.ToDouble(taxPercent);
            return amount * (1.0 + percent / 100.0);
        }
    }
}