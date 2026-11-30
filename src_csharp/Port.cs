namespace Seaport
{
    public class Port
    {
        private string _portName = "Standard Port";
        private Dock _mainDock;
        public Port()
        {
            _mainDock = new Dock();
        }
        public Port(string portName)
        {
            _portName = portName;
            _mainDock = new Dock();
        }
        public Port(string portName, int dockNumber, double maxDepth)
        {
            _portName = portName;
            _mainDock = new Dock(dockNumber, maxDepth);
        }
        public Port(Port other)
        {
            _portName = other._portName;
            _mainDock = new Dock(other._mainDock.DockNumber, other._mainDock.Maxdepth);
        }
        public string PortName => _portName;
        public void SetPortName(string newName)
        {
            if (!string.IsNullOrWhiteSpace(newName))
            {
                _portName = newName;
            }
        }
        public void OpenPort()
        {
            Console.WriteLine($"[Действие] Порт '{_portName}' открыл навигацию.\n");
        }
        public void RegisterShip(BaseShip ship)
        {
            Console.WriteLine($"[Регистрация] Порт '{_portName}' зарегистрировал судно: {ship.Describe()}");
        }
        public void DockShipInPort(BaseShip ship)
        {
            Console.WriteLine($"Порт '{_portName}' перенаправляет корабль на причал.\n");
            _mainDock.MoorShip(ship);
        }
        public void FreePortDock()
        {
            _mainDock.ReleaseShip();
        }
        public override string ToString()
        {
            return $"Порт - '{_portName}', причал №{_mainDock.DockNumber}, статус: {_mainDock.OccupiedShipName}\n";
        }
    }
}