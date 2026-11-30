using System;

namespace Seaport
{
    public abstract class BaseShip
    {
        private const string BASE_NAME = "Unknown ship";
        private const string BASE_CARGO = "None";

        private static int _shipCounter = 0;

        private readonly int _id;
        private string _name;
        private string _cargoType;

        protected double _cargoWeight;
        protected Port _homePort;

        protected BaseShip()
            : this(BASE_NAME, BASE_CARGO, 0.0, new Port())
        {
        }

        protected BaseShip(string name, string baseCargo, double cargoWeight, Port? homePort = null)
        {
            this._id = ++_shipCounter;
            this._name = name;
            this._cargoType = baseCargo;
            this._homePort = homePort ?? new Port();

            if (cargoWeight < 0.0)
            {
                Console.WriteLine("[Ошибка] Вес груза не может быть отрицательным. Установлено значение 0.0.");
                this._cargoWeight = 0.0;
            }
            else
            {
                this._cargoWeight = cargoWeight;
            }
        }

        protected BaseShip(BaseShip other)
        {
            this._id = ++_shipCounter;
            this._name = other._name + " (Копия)";
            this._cargoType = other._cargoType;
            this._cargoWeight = other._cargoWeight;
            this._homePort = new Port(other._homePort);
        }

        public int Id => _id;
        public string Name => _name;
        public string CargoType => _cargoType;
        public double CargoWeight => _cargoWeight;
        public string PortName => _homePort.PortName;

        public static int GetTotalShipsCreated() => _shipCounter;

        protected string FormatHeader()
        {
            return $"[ID #{_id}] Корабль \"{_name}\" | Порт приписки: {_homePort.PortName}";
        }

        public abstract double CalculatePortFee();

        public abstract BaseShip DeepCopy();

        public BaseShip ShallowCopy()
        {
            return (BaseShip)this.MemberwiseClone();
        }

        public virtual string Describe()
        {
            return $"{FormatHeader()} | Груз: {_cargoType}, Вес: {_cargoWeight} т.";
        }

        public virtual void UnloadCargo(double amount)
        {
            if (amount < 0.0 || amount > CargoWeight)
            {
                Console.WriteLine("[Отказ] С корабля невозможно выгрузить отрицательный или больший груз, который на нём находится.\n");
                return;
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
    }
}