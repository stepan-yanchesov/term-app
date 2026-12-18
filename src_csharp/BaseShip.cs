using System;

namespace Seaport
{
    public abstract class BaseShip : IComparable<BaseShip>
    {
        private const string BASE_NAME = "Unknown ship";
        private const string BASE_CARGO = "None";

        private static int _shipCounter = 0;

        private readonly int _id;
        private string _name;
        private string _cargoType;
        private IPortTariffPolicy _tariffPolicy;

        protected double _cargoWeight;
        protected Port _homePort;

        protected BaseShip()
            : this(BASE_NAME, BASE_CARGO, 0.0, new Port())
        {
        }

        protected BaseShip(string name, string baseCargo, double cargoWeight,
                           Port? homePort = null, IPortTariffPolicy? tariffPolicy = null)
        {
            if (cargoWeight < 0.0)
            {
                throw new PortOperationException("Вес груза не может быть отрицательным!", name, 102);
            }

            this._id = ++_shipCounter;
            this._name = name;
            this._cargoType = baseCargo;
            this._cargoWeight = cargoWeight;
            this._homePort = homePort ?? new Port();
            this._tariffPolicy = tariffPolicy ?? new StandardTariffPolicy();
        }

        protected BaseShip(BaseShip other)
        {
            this._id = ++_shipCounter;
            this._name = other._name + " (Копия)";
            this._cargoType = other._cargoType;
            this._cargoWeight = other._cargoWeight;
            this._homePort = new Port(other._homePort);
            this._tariffPolicy = other._tariffPolicy;
        }

        public int Id => _id;
        public string Name => _name;
        public string CargoType => _cargoType;
        public double CargoWeight => _cargoWeight;
        public string PortName => _homePort.PortName;
        public string TariffPolicyName => _tariffPolicy.PolicyName;

        public static int GetTotalShipsCreated() => _shipCounter;

        protected string FormatHeader()
        {
            return $"[ID #{_id}] Корабль \"{_name}\" | Порт приписки: {_homePort.PortName}";
        }

        public abstract double CalculatePortFee();
        public abstract BaseShip DeepCopy();
        public abstract void LoadCargo(double amount, string cargoType);

        public virtual string Describe()
        {
            return $"{FormatHeader()} | Груз: {_cargoType}, Вес: {_cargoWeight} т.";
        }

        public string GetCategory()
        {
            return "Базовое морское судно (BaseShip)";
        }

        public void SetTariffPolicy(IPortTariffPolicy policy)
        {
            _tariffPolicy = policy ?? throw new PortOperationException("Тарифная политика не может быть null!", _name, 103);
            Console.WriteLine($"[Тариф] Для судна \"{_name}\" установлена политика: {_tariffPolicy.PolicyName}");
        }

        public double CalculateFinalPortFee()
        {
            return _tariffPolicy.ApplyTariff(CalculatePortFee());
        }

        public int CompareTo(BaseShip? other)
        {
            if (other == null) return 1;
            return CalculateFinalPortFee().CompareTo(other.CalculateFinalPortFee());
        }

        public BaseShip ShallowCopy()
        {
            return (BaseShip)this.MemberwiseClone();
        }

        public virtual void UnloadCargo(double amount)
        {
            if (amount <= 0.0 || amount > CargoWeight)
            {
                throw new PortOperationException("Невозможно выгрузить отрицательный или превышающий наличие груз!", _name, 105);
            }
            _cargoWeight -= amount;
            Console.WriteLine($"[Успех] С корабля '{_name}' выгружено {amount} т.\n");
        }

        public void Refuel()
        {
            Console.WriteLine($"[Успех] Корабль '{_name}' успешно заправлен топливом.\n");
        }

        public void DockAtCurrentPort()
        {
            _homePort.RegisterShip(this);
        }

        public void RenamePort(string newPortName)
        {
            _homePort.SetPortName(newPortName);
        }

        public override string ToString()
        {
            return Describe() + "\n";
        }

        public override bool Equals(object? obj)
        {
            if (ReferenceEquals(this, obj)) return true;
            if (obj is not BaseShip other) return false;
            return _name == other._name && _cargoType == other._cargoType;
        }

        public override int GetHashCode()
        {
            return HashCode.Combine(_name, _cargoType);
        }

        public static bool operator ==(BaseShip? left, BaseShip? right)
        {
            if (ReferenceEquals(left, right)) return true;
            if (left is null || right is null) return false;
            return left.Equals(right);
        }

        public static bool operator !=(BaseShip? left, BaseShip? right)
        {
            return !(left == right);
        }

        public static bool operator <(BaseShip left, BaseShip right)
        {
            if (left is null) throw new ArgumentNullException(nameof(left));
            if (right is null) throw new ArgumentNullException(nameof(right));
            return left.CalculateFinalPortFee() < right.CalculateFinalPortFee();
        }

        public static bool operator >(BaseShip left, BaseShip right)
        {
            if (left is null) throw new ArgumentNullException(nameof(left));
            if (right is null) throw new ArgumentNullException(nameof(right));
            return left.CalculateFinalPortFee() > right.CalculateFinalPortFee();
        }
    }
}