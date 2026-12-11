namespace Seaport
{
    public struct PortFee
    {
        public double Amount { get; }

        public PortFee(double amount)
        {
            Amount = amount;
        }

        public static PortFee operator +(PortFee left, PortFee right)
        {
            return new PortFee(left.Amount + right.Amount);
        }

        public override string ToString() => $"{Amount:F2} у.е.";
    }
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