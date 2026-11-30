using System;

using static System.Math;
using FleetList = System.Collections.Generic.List<Seaport.BaseShip>;

namespace Seaport
{
    public class PortLog : IDisposable
    {
        public PortLog() => Console.WriteLine("[Log] Ресурс PortLog выделен (файл журнала открыт).");
        public void Write(string message) => Console.WriteLine($"[Log] Запись: {message}");

        public void Dispose()
        {
            Console.WriteLine("[Log] Метод Dispose вызван: PortLog освобожден без деструктора.");
        }
    }

    class Program
    {
        static void Main(string[] args)
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            Console.WriteLine("1. Работа порта и массив BaseShip");
            Port myPort = new Port("Морской Северный", 1, 16.0);
            myPort.OpenPort();

            FleetList fleet = new FleetList
            {
                new ContainerShip("Виктория", 400, 25, 20.0, myPort),
                new Tanker("Надежда", "Сырая нефть", -50.0, 20000.0, true, myPort),
                new Tanker("Каспий", "Мазут", 8000.0, 12000.0, false, myPort)
            };

            Console.WriteLine($"Всего создано судов (static): {BaseShip.GetTotalShipsCreated()}\n");

            foreach (BaseShip ship in fleet)
            {
                Console.WriteLine(ship.Describe());
                ship.DockAtCurrentPort();
            }

            Console.WriteLine("\n--- Швартовка и выгрузка ---");
            myPort.DockShipInPort(fleet[0]);
            Console.WriteLine(myPort.ToString());

            myPort.DockShipInPort(fleet[1]);
            myPort.FreePortDock();
            Console.WriteLine(myPort.ToString());

            fleet[0].UnloadCargo(100.0);
            Console.WriteLine(fleet[0].Describe());

            Console.WriteLine("\n 2. Поверхностная и глубокая копия");
            Port testPort = new Port("Порт Балтийск");
            ContainerShip originalShip = new ContainerShip("Балтика", 200, 10, 24.0, testPort);

            BaseShip shallowCopy = originalShip.ShallowCopy();
            BaseShip deepCopy = originalShip.DeepCopy();

            shallowCopy.RenamePort("Порт Усть-Луга (изменено через поверхностную копию)");
            deepCopy.RenamePort("Порт Владивосток (независимый порт)");

            Console.WriteLine($"Оригинал:         {originalShip.PortName}");
            Console.WriteLine($"Поверхн. копия:   {shallowCopy.PortName}");
            Console.WriteLine($"Глубокая копия:   {deepCopy.PortName}");

            Console.WriteLine("\n 3. Сравнение объектов по содержимому");
            Tanker t1 = new Tanker("Арктика", "СПГ", 5000.0, 15000.0, true, myPort);
            Tanker t2 = new Tanker("Арктика", "СПГ", 9000.0, 20000.0, false, testPort);
            Console.WriteLine($"t1.Equals(t2): {t1.Equals(t2)} | HashCodes: {t1.GetHashCode()} == {t2.GetHashCode()}");

            Console.WriteLine("\n4. Использование using var и using static");
            double rawOverdue = -15.5;
            double penaltyDays = Max(0.0, rawOverdue);
            Console.WriteLine($"Дней просрочки: {penaltyDays}");

            {
                using var log = new PortLog();
                log.Write("Корабль зашел в порт.");
                log.Write("Началась выгрузка.");
            }

            Console.WriteLine("\nПрограмма завершена");
        }
    }
}