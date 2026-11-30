using System;

namespace Seaport
{
    public sealed class ContainerShip : BaseShip
    {
        private readonly int _maxContainers;
        private int _currentContainers;
        private readonly double _standardContainerWeight;

        public ContainerShip(string name, int maxContainers, int currentContainers,
                             double standardContainerWeight = 24.0, Port? homePort = null)
            : base(name, "Контейнеры (TEU)", currentContainers * standardContainerWeight, homePort)
        {
            _maxContainers = maxContainers > 0 ? maxContainers : 50;
            _standardContainerWeight = standardContainerWeight > 0 ? standardContainerWeight : 24.0;

            if (currentContainers < 0 || currentContainers > _maxContainers)
            {
                Console.WriteLine("[Ошибка] Некорректное число контейнеров. Установлено 0.");
                _currentContainers = 0;
                _cargoWeight = 0.0;
            }
            else
            {
                _currentContainers = currentContainers;
            }
        }

        public ContainerShip(ContainerShip other)
            : base(other)
        {
            _maxContainers = other._maxContainers;
            _currentContainers = other._currentContainers;
            _standardContainerWeight = other._standardContainerWeight;
        }

        public int MaxContainers => _maxContainers;
        public int CurrentContainers => _currentContainers;
        public double StandardContainerWeight => _standardContainerWeight;

        public override double CalculatePortFee()
        {
            return 500.0 + _currentContainers * 25.0;
        }

        public override BaseShip DeepCopy()
        {
            return new ContainerShip(this);
        }

        public override string Describe()
        {
            return $"{FormatHeader()} [Контейнеровоз] | Контейнеры: {_currentContainers}/{_maxContainers} шт. " +
                   $"(по {_standardContainerWeight} т) | Общий вес: {_cargoWeight} т. | Сбор: {CalculatePortFee()} у.е.";
        }

        public override void UnloadCargo(double amount)
        {
            base.UnloadCargo(amount);
            _currentContainers = (int)(_cargoWeight / _standardContainerWeight);
        }
    }
}