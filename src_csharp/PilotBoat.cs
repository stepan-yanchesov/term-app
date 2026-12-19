namespace Seaport
{
    public sealed class PilotBoat : BaseShip
    {
        private readonly int _pilotsOnBoard;

        public PilotBoat(string name, int pilotsOnBoard, Port? homePort = null)
            : base(name, "Служебный рейс", 0.0, homePort)
        {
            _pilotsOnBoard = pilotsOnBoard > 0 ? pilotsOnBoard : 1;
        }

        public PilotBoat(PilotBoat other)
            : base(other)
        {
            _pilotsOnBoard = other._pilotsOnBoard;
        }

        public int PilotsOnBoard => _pilotsOnBoard;

        public override double CalculatePortFee() => 150.0;
        public override BaseShip DeepCopy() => new PilotBoat(this);

        public new string GetCategory()
        {
            return "Служебный лоцманский катер (PilotBoat)";
        }

        public override string Describe()
        {
            return $"{FormatHeader()} [Лоцманский катер] | Лоцманов на борту: {_pilotsOnBoard} | Итоговый сбор: {CalculateFinalPortFee()} у.е.";
        }

        public override void LoadCargo(double amount, string cargoType)
        {
            throw new PortOperationException("Лоцманский катер не предназначен для перевозки коммерческих грузов!", Name, 401);
        }
    }
}