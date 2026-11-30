using System;

namespace Seaport
{
    public class Tanker : BaseShip
    {
        private readonly double _tankCapacity;
        private readonly bool _hasDoubleHull;

        public Tanker(string name, string liquidType, double cargoWeight,
                      double tankCapacity, bool hasDoubleHull, Port? homePort = null)
            : base(name, liquidType, cargoWeight, homePort)
        {
            _tankCapacity = tankCapacity > 0 ? tankCapacity : 5000.0;
            _hasDoubleHull = hasDoubleHull;

            if (_cargoWeight > _tankCapacity)
            {
                Console.WriteLine("[Ошибка] Груз превышает объём танков. Ограничено вместимостью танков.");
                _cargoWeight = _tankCapacity;
            }
        }

        public Tanker(Tanker other)
            : base(other)
        {
            _tankCapacity = other._tankCapacity;
            _hasDoubleHull = other._hasDoubleHull;
        }

        public double TankCapacity => _tankCapacity;
        public bool HasDoubleHull => _hasDoubleHull;

        public override double CalculatePortFee()
        {
            double baseFee = 1000.0 + _cargoWeight * 0.8;
            return _hasDoubleHull ? baseFee : baseFee * 1.5;
        }

        public override BaseShip DeepCopy()
        {
            return new Tanker(this);
        }

        public override string Describe()
        {
            string hullInfo = _hasDoubleHull ? "Двойной корпус" : "Одинарный корпус";
            return $"{base.Describe()} | [Танкер] Танки: {_cargoWeight}/{_tankCapacity} т ({hullInfo}) | Сбор: {CalculatePortFee()} у.е.";
        }
    }
}