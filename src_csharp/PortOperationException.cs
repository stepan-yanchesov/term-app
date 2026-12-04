using System;

namespace Seaport
{
    public class PortOperationException : Exception
    {
        public string EntityName { get; }
        public int ErrorCode { get; }

        public PortOperationException(string message, string entityName = "Неизвестный объект", int errorCode = 100)
            : base(message)
        {
            EntityName = entityName;
            ErrorCode = errorCode;
        }
    }

    public class CargoOverloadException : PortOperationException
    {
        public double ExcessWeight { get; }

        public CargoOverloadException(string message, string shipName, double excessWeight)
            : base(message, shipName, 201)
        {
            ExcessWeight = excessWeight;
        }
    }
}