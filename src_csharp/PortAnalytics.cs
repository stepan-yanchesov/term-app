using System;

namespace Seaport
{
    public enum HarborZone
    {
        InnerHarbor = 0,
        MainChannel = 1,
        OuterRoads = 2
    }

    public abstract record FeeSettlement;
    public sealed record CashSettlement(PortFee Amount) : FeeSettlement;
    public sealed record BankTransferSettlement(PortFee Amount, string PaymentOrderNumber) : FeeSettlement;
    public sealed record EcoGrantExemption(string ProgramName) : FeeSettlement;

    public static class PortAnalytics
    {
        public static readonly PortFee[] ZonePilotageRates =
        {
            new(300.0),
            new(550.0),
            new(900.0)
        };

        public static PortFee SumFees(ReadOnlySpan<PortFee> fees)
        {
            PortFee total = new(0.0);
            foreach (ref readonly PortFee fee in fees)
            {
                total += fee;
            }
            return total;
        }
    }
}