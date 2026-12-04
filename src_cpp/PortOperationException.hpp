#pragma once

#include <stdexcept>
#include <string>

namespace seaport
{
    class PortOperationException : public std::runtime_error
    {
    private:
        std::string m_entityName;
        int m_errorCode;

    public:
        PortOperationException(const std::string& message,
            const std::string& entityName = "Неизвестный объект",
            int errorCode = 100)
            : std::runtime_error(message),
            m_entityName(entityName),
            m_errorCode(errorCode)
        {
        }

        [[nodiscard]] const std::string& GetEntityName() const noexcept { return m_entityName; }
        [[nodiscard]] int GetErrorCode() const noexcept { return m_errorCode; }
    };

    class CargoOverloadException : public PortOperationException
    {
    private:
        double m_excessWeight;

    public:
        CargoOverloadException(const std::string& message,
            const std::string& shipName,
            double excessWeight)
            : PortOperationException(message, shipName, 201),
            m_excessWeight(excessWeight)
        {
        }

        [[nodiscard]] double GetExcessWeight() const noexcept { return m_excessWeight; }
    };
}