namespace Seaport
{
    public interface IPortTariffPolicy
    {
        double ApplyTariff(double rawFee);
        string PolicyName { get; }
    }

    public sealed class StandardTariffPolicy : IPortTariffPolicy
    {
        public double ApplyTariff(double rawFee) => rawFee;
        public string PolicyName => "Стандартный портовый тариф (100%)";
    }

    public sealed class EcoDiscountTariffPolicy : IPortTariffPolicy
    {
        private readonly double _discountRate;

        public EcoDiscountTariffPolicy(double discountRate = 0.25)
        {
            _discountRate = discountRate;
        }

        public double ApplyTariff(double rawFee) => rawFee * (1.0 - _discountRate);
        public string PolicyName => $"Льготный эко-тариф (скидка {(int)(_discountRate * 100)}%)";
    }
}