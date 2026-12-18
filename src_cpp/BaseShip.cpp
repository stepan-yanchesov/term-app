#include "BaseShip.hpp"
#include <iostream>
#include <sstream>
#include <utility>

namespace seaport
{
    int BaseShip::s_shipCounter = 0;

    BaseShip::BaseShip()
        : m_name("Неизвестное судно"),
        m_displacement(1000.0),
        m_cargoWeight(0.0),
        m_cargoType("Пусто"),
        m_isAtSea(false),
        m_id(++s_shipCounter),
        m_port(std::make_shared<Port>()),
        m_tariffPolicy(std::make_unique<StandardTariffPolicy>())
    {
        std::cout << "[BaseShip] Конструктор по умолчанию (ID: " << m_id << ")\n";
    }

    BaseShip::BaseShip(const std::string& name, double displacement, double cargoWeight,
        const std::string& cargoType, std::shared_ptr<Port> port,
        std::unique_ptr<IPortTariffPolicy> tariffPolicy)
        : m_name(name),
        m_displacement(displacement),
        m_cargoWeight(cargoWeight),
        m_cargoType(cargoType),
        m_isAtSea(false),
        m_id(++s_shipCounter),
        m_port(std::move(port)),
        m_tariffPolicy(tariffPolicy ? std::move(tariffPolicy) : std::make_unique<StandardTariffPolicy>())
    {
        if (displacement <= 0)
        {
            throw PortOperationException("Водоизмещение должно быть положительным!", name, 101);
        }
        if (cargoWeight < 0)
        {
            throw PortOperationException("Вес груза не может быть отрицательным!", name, 102);
        }
        if (cargoWeight > displacement)
        {
            throw CargoOverloadException("Начальный вес груза превышает водоизмещение!", name, cargoWeight - displacement);
        }
        if (!m_port)
        {
            m_port = std::make_shared<Port>();
        }
        std::cout << "[BaseShip] Параметризованный конструктор: " << m_name << " (ID: " << m_id << ")\n";
    }

    BaseShip::BaseShip(const BaseShip& other)
        : m_name(other.m_name + " (Копия)"),
        m_displacement(other.m_displacement),
        m_cargoWeight(other.m_cargoWeight),
        m_cargoType(other.m_cargoType),
        m_isAtSea(other.m_isAtSea),
        m_id(++s_shipCounter),
        m_port(other.m_port ? std::make_shared<Port>(*other.m_port) : nullptr),
        m_tariffPolicy(other.m_tariffPolicy ? other.m_tariffPolicy->ClonePolicy() : std::make_unique<StandardTariffPolicy>())
    {
        std::cout << "[BaseShip] Конструктор глубокого копирования: " << m_name << " (ID: " << m_id << ")\n";
    }

    BaseShip::BaseShip(const BaseShip& other, ShallowCopyTag)
        : m_name(other.m_name + " (Поверхн. копия)"),
        m_displacement(other.m_displacement),
        m_cargoWeight(other.m_cargoWeight),
        m_cargoType(other.m_cargoType),
        m_isAtSea(other.m_isAtSea),
        m_id(++s_shipCounter),
        m_port(other.m_port),
        m_tariffPolicy(other.m_tariffPolicy ? other.m_tariffPolicy->ClonePolicy() : std::make_unique<StandardTariffPolicy>())
    {
        std::cout << "[BaseShip] Конструктор поверхностного копирования: " << m_name << " (ID: " << m_id << ")\n";
    }

    BaseShip::BaseShip(BaseShip&& other) noexcept
        : m_name(std::move(other.m_name)),
        m_displacement(other.m_displacement),
        m_cargoWeight(other.m_cargoWeight),
        m_cargoType(std::move(other.m_cargoType)),
        m_isAtSea(other.m_isAtSea),
        m_id(other.m_id),
        m_port(std::move(other.m_port)),
        m_tariffPolicy(std::move(other.m_tariffPolicy))
    {
        other.m_displacement = 0.0;
        other.m_cargoWeight = 0.0;
        other.m_id = -1;
        std::cout << "[BaseShip] Конструктор перемещения (ID: " << m_id << ")\n";
    }

    BaseShip& BaseShip::operator=(const BaseShip& other)
    {
        if (this == &other)
        {
            return *this;
        }
        m_name = other.m_name;
        m_displacement = other.m_displacement;
        m_cargoWeight = other.m_cargoWeight;
        m_cargoType = other.m_cargoType;
        m_isAtSea = other.m_isAtSea;
        m_port = other.m_port ? std::make_shared<Port>(*other.m_port) : nullptr;
        m_tariffPolicy = other.m_tariffPolicy ? other.m_tariffPolicy->ClonePolicy() : std::make_unique<StandardTariffPolicy>();
        return *this;
    }

    BaseShip& BaseShip::operator=(BaseShip&& other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }
        m_name = std::move(other.m_name);
        m_displacement = other.m_displacement;
        m_cargoWeight = other.m_cargoWeight;
        m_cargoType = std::move(other.m_cargoType);
        m_isAtSea = other.m_isAtSea;
        m_id = other.m_id;
        m_port = std::move(other.m_port);
        m_tariffPolicy = std::move(other.m_tariffPolicy);

        other.m_displacement = 0.0;
        other.m_cargoWeight = 0.0;
        other.m_id = -1;
        return *this;
    }

    BaseShip::~BaseShip() noexcept
    {
        std::cout << "[BaseShip] Виртуальный деструктор: " << m_name << " (ID: " << m_id << ")\n";
    }

    std::string BaseShip::FormatHeader() const
    {
        std::ostringstream oss;
        oss << "[ID #" << m_id << "] Судно \"" << m_name << "\" | Порт: " << GetPortName()
            << " | Статус: " << (m_isAtSea ? "В море" : "В порту");
        return oss.str();
    }

    std::string BaseShip::Describe() const
    {
        std::ostringstream oss;
        oss << FormatHeader() << " | Водоизмещение: " << m_displacement << " т | Груз: "
            << m_cargoWeight << " т (" << m_cargoType << ")";
        return oss.str();
    }

    std::string BaseShip::GetCategory() const
    {
        return "Базовое морское судно (BaseShip)";
    }

    void BaseShip::SetTariffPolicy(std::unique_ptr<IPortTariffPolicy> policy)
    {
        if (!policy)
        {
            throw PortOperationException("Попытка установить пустую тарифную политику!", m_name, 103);
        }
        m_tariffPolicy = std::move(policy);
        std::cout << "[Тариф] Для судна \"" << m_name << "\" установлена политика: "
            << m_tariffPolicy->GetPolicyName() << "\n";
    }

    double BaseShip::CalculateFinalPortFee() const
    {
        double rawFee = CalculatePortFee();
        return m_tariffPolicy ? m_tariffPolicy->ApplyTariff(rawFee) : rawFee;
    }

    std::string BaseShip::GetTariffPolicyName() const
    {
        return m_tariffPolicy ? m_tariffPolicy->GetPolicyName() : "Без тарифа";
    }

    void BaseShip::UnloadCargo(double weight)
    {
        if (m_isAtSea)
        {
            throw PortOperationException("Нельзя разгружать судно в открытом море!", m_name, 104);
        }
        if (weight <= 0)
        {
            throw PortOperationException("Вес выгрузки должен быть положительным!", m_name, 105);
        }
        if (weight > m_cargoWeight)
        {
            m_cargoWeight = 0;
            m_cargoType = "Пусто";
        }
        else
        {
            m_cargoWeight -= weight;
            if (m_cargoWeight == 0)
            {
                m_cargoType = "Пусто";
            }
        }
    }

    void BaseShip::Depart()
    {
        if (m_isAtSea)
        {
            std::cout << m_name << " уже находится в море.\n";
        }
        else
        {
            m_isAtSea = true;
            std::cout << m_name << " вышло в рейс из порта " << GetPortName() << ".\n";
        }
    }

    void BaseShip::Arrive()
    {
        if (!m_isAtSea)
        {
            std::cout << m_name << " уже стоит в порту.\n";
        }
        else
        {
            m_isAtSea = false;
            std::cout << m_name << " прибыло в порт " << GetPortName() << ".\n";
        }
    }

    void BaseShip::DockAtCurrentPort() const
    {
        if (!m_port)
        {
            throw PortOperationException("У судна не назначен порт приписки!", m_name, 106);
        }
        if (m_isAtSea)
        {
            throw PortOperationException("Нельзя зарегистрировать в порту судно, находящееся в море!", m_name, 107);
        }
        m_port->RegisterShip(*this);
    }

    void BaseShip::RenamePort(std::string_view newPortName)
    {
        if (m_port)
        {
            m_port->SetPortName(newPortName);
        }
    }

    std::string BaseShip::ParseRegistryCode(const std::string& registryCode) const
    {
        std::size_t firstDash = registryCode.find('-');
        if (firstDash == std::string::npos)
        {
            return "Неверный формат кода: " + registryCode;
        }

        std::size_t secondDash = registryCode.find('-', firstDash + 1);
        if (secondDash == std::string::npos)
        {
            return "Неверный формат кода: " + registryCode;
        }

        std::string country = registryCode.substr(0, firstDash);
        std::string portCode = registryCode.substr(firstDash + 1, secondDash - firstDash - 1);
        std::string serialNumber = registryCode.substr(secondDash + 1);

        std::string result = "Судно " + m_name + " -> Реестр: ";
        if (country == "RU")
        {
            result += "РФ (порт " + portCode + ", №" + serialNumber + ")";
        }
        else
        {
            result += "Иностранный [" + country + "] (порт " + portCode + ", №" + serialNumber + ")";
        }
        return result;
    }

    std::string BaseShip::GetPortName() const
    {
        return m_port ? m_port->GetPortName() : "Не назначен";
    }

    int BaseShip::GetTotalShipsCreated()
    {
        return s_shipCounter;
    }

    void BaseShip::ResetCounter()
    {
        s_shipCounter = 0;
    }
    bool BaseShip::operator==(const BaseShip& other) const
    {
        return m_name == other.m_name && m_cargoType == other.m_cargoType;
    }

    bool BaseShip::operator!=(const BaseShip& other) const
    {
        return !(*this == other);
    }

    bool BaseShip::operator<(const BaseShip& other) const
    {
        return CalculateFinalPortFee() < other.CalculateFinalPortFee();
    }

    std::ostream& operator<<(std::ostream& os, const BaseShip& ship)
    {
        os << ship.Describe();
        return os;
    }
}