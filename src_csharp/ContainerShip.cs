using System;

namespace Seaport
{
    public sealed class ContainerShip : BaseShip, IInspectable
    {
        private readonly int _maxContainers;
        private int _currentContainers;
        private readonly double _standardContainerWeight;
        private bool _inspectionCleared;

        public ContainerShip(string name, int maxContainers, int currentContainers,
                             double standardContainerWeight = 24.0, Port? homePort = null,
                             IPortTariffPolicy? tariffPolicy = null)
            : base(name, "Контейнеры (TEU)", currentContainers * standardContainerWeight, homePort, tariffPolicy)
        {
            if (standardContainerWeight <= 0)
                throw new PortOperationException("Стандартный вес контейнера должен быть положительным!", name, 201);
            if (maxContainers <= 0)
                throw new PortOperationException("Вместимость контейнеров должна быть положительной!", name, 202);
            if (currentContainers < 0 || currentContainers > maxContainers)
                throw new CargoOverloadException("Превышена контейнеровместимость!", name,
                    (currentContainers - maxContainers) * standardContainerWeight);

            _maxContainers = maxContainers;
            _currentContainers = currentContainers;
            _standardContainerWeight = standardContainerWeight;
            _inspectionCleared = false;
        }

        public ContainerShip(ContainerShip other)
            : base(other)
        {
            _maxContainers = other._maxContainers;
            _currentContainers = other._currentContainers;
            _standardContainerWeight = other._standardContainerWeight;
            _inspectionCleared = other._inspectionCleared;
        }

        public int MaxContainers => _maxContainers;
        public int CurrentContainers => _currentContainers;
        public double StandardContainerWeight => _standardContainerWeight;
        public bool IsInspectionPassed => _inspectionCleared;

        public override double CalculatePortFee()
        {
            return 500.0 + _currentContainers * 25.0;
        }

        public override BaseShip DeepCopy() => new ContainerShip(this);

        public new string GetCategory()
        {
            return "Грузовой контейнеровоз (ContainerShip)";
        }

        public override string Describe()
        {
            return $"{FormatHeader()} [Контейнеровоз SEALED] | Контейнеры: {_currentContainers}/{_maxContainers} шт. " +
                   $"(по {_standardContainerWeight} т) | Итоговый сбор: {CalculateFinalPortFee()} у.е. ({TariffPolicyName})";
        }

        public override void LoadCargo(double amount, string cargoType)
        {
            if (amount <= 0)
                throw new PortOperationException("Вес груза должен быть положительным!", Name, 204);

            int containersToAdd = (int)Math.Ceiling(amount / _standardContainerWeight);
            if (_currentContainers + containersToAdd > _maxContainers)
            {
                double excess = (_currentContainers + containersToAdd - _maxContainers) * _standardContainerWeight;
                throw new CargoOverloadException("Превышена контейнеровместимость судна!", Name, excess);
            }

            _currentContainers += containersToAdd;
            _cargoWeight = _currentContainers * _standardContainerWeight;
            _inspectionCleared = false;
            Console.WriteLine($"[Успех] {Name}: загружено {containersToAdd} конт. ({_cargoWeight} т).\n");
        }

        public override void UnloadCargo(double amount)
        {
            base.UnloadCargo(amount);
            _currentContainers = (int)(_cargoWeight / _standardContainerWeight);
        }

        public string PerformInspection()
        {
            _inspectionCleared = true;
            return $"[Таможенный досмотр] Контейнеровоз \"{Name}\": пломбы на {_currentContainers} контейнерах проверены.";
        }
    }
}