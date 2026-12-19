using System;

namespace Seaport
{
    public readonly struct PortFee : IComparable<PortFee>, IEquatable<PortFee>
    {
        public double Amount { get; }

        public PortFee(double amount)
        {
            Amount = amount;
        }

        public static PortFee operator +(PortFee left, PortFee right) => new(left.Amount + right.Amount);
        public static PortFee operator *(PortFee fee, double factor) => new(fee.Amount * factor);

        public int CompareTo(PortFee other) => Amount.CompareTo(other.Amount);
        public bool Equals(PortFee other) => Amount.Equals(other.Amount);
        public override bool Equals(object? obj) => obj is PortFee other && Equals(other);
        public override int GetHashCode() => Amount.GetHashCode();

        public static bool operator ==(PortFee left, PortFee right) => left.Equals(right);
        public static bool operator !=(PortFee left, PortFee right) => !left.Equals(right);
        public static bool operator <(PortFee left, PortFee right) => left.CompareTo(right) < 0;
        public static bool operator >(PortFee left, PortFee right) => left.CompareTo(right) > 0;
        public static bool operator <=(PortFee left, PortFee right) => left.CompareTo(right) <= 0;
        public static bool operator >=(PortFee left, PortFee right) => left.CompareTo(right) >= 0;

        public override string ToString() => $"{Amount:F2} у.е.";
    }

    // Пункт 6 ЛР 7: хранение поведения в поле делегата Func<>
    public sealed class DynamicTariffCalculator
    {
        private Func<double, PortFee> _tariffRule;

        public DynamicTariffCalculator(Func<double, PortFee> initialRule)
        {
            _tariffRule = initialRule ?? throw new ArgumentNullException(nameof(initialRule));
        }

        public void SetTariffRule(Func<double, PortFee> newRule)
        {
            _tariffRule = newRule ?? throw new ArgumentNullException(nameof(newRule));
        }

        public PortFee Calculate(double rawFee) => _tariffRule(rawFee);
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