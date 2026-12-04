using System;

namespace Seaport
{
    public class Tanker : BaseShip, IInspectable
    {
        private readonly double _tankCapacity;
        private readonly bool _hasDoubleHull;
        private bool _inspectionCleared;

        public Tanker(string name, string liquidType, double cargoWeight,
                      double tankCapacity, bool hasDoubleHull, Port? homePort = null,
                      IPortTariffPolicy? tariffPolicy = null)
            : base(name, liquidType, cargoWeight, homePort, tariffPolicy)
        {
            if (tankCapacity <= 0)
                throw new PortOperationException("Объём танков должен быть положительным!", name, 301);
            if (cargoWeight > tankCapacity)
                throw new CargoOverloadException("Объём груза превышает вместимость танков!", name, cargoWeight - tankCapacity);

            _tankCapacity = tankCapacity;
            _hasDoubleHull = hasDoubleHull;
            _inspectionCleared = false;
        }

        public Tanker(Tanker other)
            : base(other)
        {
            _tankCapacity = other._tankCapacity;
            _hasDoubleHull = other._hasDoubleHull;
            _inspectionCleared = other._inspectionCleared;
        }

        public double TankCapacity => _tankCapacity;
        public bool HasDoubleHull => _hasDoubleHull;
        public bool IsInspectionPassed => _inspectionCleared;

        public override double CalculatePortFee()
        {
            double baseFee = 1000.0 + _cargoWeight * 0.8;
            return _hasDoubleHull ? baseFee : baseFee * 1.5;
        }

        public override BaseShip DeepCopy() => new Tanker(this);

        public new string GetCategory()
        {
            return "Наливной танкер (Tanker)";
        }

        public override string Describe()
        {
            string hullInfo = _hasDoubleHull ? "Двойной корпус" : "Одинарный корпус";
            return $"{base.Describe()} | [Танкер] Танки: {_cargoWeight}/{_tankCapacity} т ({hullInfo}) | Итоговый сбор: {CalculateFinalPortFee()} у.е. ({TariffPolicyName})";
        }

        public override void LoadCargo(double amount, string cargoType)
        {
            if (amount <= 0)
                throw new PortOperationException("Масса наливного груза должна быть положительной!", Name, 303);
            if (_cargoWeight + amount > _tankCapacity)
                throw new CargoOverloadException("Превышена вместимость танков!", Name, (_cargoWeight + amount) - _tankCapacity);
            if (_cargoWeight > 0 && CargoType != cargoType)
                throw new PortOperationException("Нельзя смешивать разные типы жидкостей в танках!", Name, 304);

            _cargoWeight += amount;
            _inspectionCleared = false;
            Console.WriteLine($"[Успех] {Name}: закачано {amount} т ({cargoType}).\n");
        }

        public string PerformInspection()
        {
            if (!_hasDoubleHull && _cargoWeight > 0)
            {
                throw new PortOperationException("Гружёный однокорпусный танкер не прошёл экологический контроль!", Name, 306);
            }
            _inspectionCleared = true;
            return $"[Экологический досмотр] Танкер \"{Name}\": герметичность танков ({CargoType}) подтверждена.";
        }
    }
}