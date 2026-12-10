#include "Tanker.hpp"
#include <iostream>
#include <sstream>
#include <utility>

namespace seaport
{
    Tanker::Tanker()
        : BaseShip(),
        m_tankCapacity(5000.0),
        m_hasDoubleHull(true),
        m_inspectionCleared(false)
    {
        m_cargoType = "Сырая нефть";
        std::cout << "[Tanker] Конструктор по умолчанию (ID: " << m_id << ")\n";
    }

    Tanker::Tanker(const std::string& name, double displacement, double cargoWeight,
        const std::string& liquidType, double tankCapacity, bool hasDoubleHull,
        std::shared_ptr<Port> port,
        std::unique_ptr<IPortTariffPolicy> tariffPolicy)
        : BaseShip(name, displacement, cargoWeight, liquidType, std::move(port), std::move(tariffPolicy)),
        m_tankCapacity(tankCapacity),
        m_hasDoubleHull(hasDoubleHull),
        m_inspectionCleared(false)
    {
        if (tankCapacity <= 0)
        {
            throw PortOperationException("Объём танков должен быть положительным!", name, 301);
        }
        if (cargoWeight > tankCapacity)
        {
            throw CargoOverloadException("Объём груза превышает вместимость танков!", name, cargoWeight - tankCapacity);
        }
        std::cout << "[Tanker] Параметризованный конструктор: " << m_name
            << " (танки: " << m_tankCapacity << " т, двойной корпус: "
            << (m_hasDoubleHull ? "да" : "нет") << ")\n";
    }

    Tanker::Tanker(const Tanker& other)
        : BaseShip(other),
        m_tankCapacity(other.m_tankCapacity),
        m_hasDoubleHull(other.m_hasDoubleHull),
        m_inspectionCleared(other.m_inspectionCleared)
    {
        std::cout << "[Tanker] Конструктор копирования: " << m_name << "\n";
    }

    Tanker::Tanker(const Tanker& other, ShallowCopyTag tag)
        : BaseShip(other, tag),
        m_tankCapacity(other.m_tankCapacity),
        m_hasDoubleHull(other.m_hasDoubleHull),
        m_inspectionCleared(other.m_inspectionCleared)
    {
        std::cout << "[Tanker] Конструктор поверхностного копирования: " << m_name << "\n";
    }

    Tanker::Tanker(Tanker&& other) noexcept
        : BaseShip(std::move(other)),
        m_tankCapacity(other.m_tankCapacity),
        m_hasDoubleHull(other.m_hasDoubleHull),
        m_inspectionCleared(other.m_inspectionCleared)
    {
        other.m_tankCapacity = 0.0;
        other.m_hasDoubleHull = false;
        other.m_inspectionCleared = false;
        std::cout << "[Tanker] Конструктор перемещения\n";
    }

    Tanker::~Tanker() noexcept
    {
        std::cout << "[Tanker] Деструктор: " << m_name << " (ID: " << m_id << ")\n";
    }

    Tanker& Tanker::operator=(const Tanker& other)
    {
        if (this == &other)
        {
            std::cout << "[Tanker] Самоприсваивание (this == &other) проигнорировано.\n";
            return *this;
        }
        BaseShip::operator=(other);
        m_tankCapacity = other.m_tankCapacity;
        m_hasDoubleHull = other.m_hasDoubleHull;
        m_inspectionCleared = other.m_inspectionCleared;
        return *this;
    }

    Tanker& Tanker::operator=(Tanker&& other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }
        BaseShip::operator=(std::move(other));
        m_tankCapacity = other.m_tankCapacity;
        m_hasDoubleHull = other.m_hasDoubleHull;
        m_inspectionCleared = other.m_inspectionCleared;

        other.m_tankCapacity = 0.0;
        other.m_hasDoubleHull = false;
        other.m_inspectionCleared = false;
        return *this;
    }

    void Tanker::LoadCargo(double weight, const std::string& type)
    {
        if (m_isAtSea)
        {
            throw PortOperationException("Нельзя перекачивать наливной груз в открытом море!", m_name, 302);
        }
        if (weight <= 0)
        {
            throw PortOperationException("Масса наливного груза должна быть положительной!", m_name, 303);
        }
        if (m_cargoWeight + weight > m_tankCapacity || m_cargoWeight + weight > m_displacement)
        {
            throw CargoOverloadException("Превышен объём танков или водоизмещение танкера!",
                m_name, (m_cargoWeight + weight) - m_tankCapacity);
        }
        if (m_cargoWeight > 0 && m_cargoType != type)
        {
            throw PortOperationException("Нельзя смешивать разные типы жидкостей в танках!", m_name, 304);
        }

        m_cargoWeight += weight;
        m_cargoType = type;
        m_inspectionCleared = false;
        std::cout << m_name << ": закачано " << weight << " т (" << m_cargoType
            << "). Заполнено: " << m_cargoWeight << "/" << m_tankCapacity << " т.\n";
    }

    void Tanker::UnloadCargo(double weight)
    {
        BaseShip::UnloadCargo(weight);
        std::cout << m_name << ": откачано " << weight << " т. Остаток в танках: "
            << m_cargoWeight << " т.\n";
    }

    void Tanker::PumpOutAll()
    {
        if (m_cargoWeight > 0)
        {
            UnloadCargo(m_cargoWeight);
        }
    }

    double Tanker::CalculatePortFee() const
    {
        double baseFee = m_displacement * 2.0 + m_cargoWeight * 0.8;
        return m_hasDoubleHull ? baseFee : baseFee * 1.5;
    }

    std::unique_ptr<BaseShip> Tanker::Clone() const
    {
        return std::make_unique<Tanker>(*this);
    }

    std::unique_ptr<BaseShip> Tanker::ShallowClone() const
    {
        return std::make_unique<Tanker>(*this, ShallowCopyTag{});
    }

    std::string Tanker::Describe() const
    {
        std::ostringstream oss;
        oss << BaseShip::Describe()
            << " | [Танкер] Танки: " << m_cargoWeight << "/" << m_tankCapacity << " т"
            << " | Двойной корпус: " << (m_hasDoubleHull ? "Да" : "Нет")
            << " | Итоговый сбор: " << CalculateFinalPortFee() << " у.е. (" << GetTariffPolicyName() << ")";
        return oss.str();
    }

    std::string Tanker::GetCategory() const
    {
        return "Наливной танкер (Tanker)";
    }

    std::string Tanker::PerformInspection()
    {
        if (m_isAtSea)
        {
            throw PortOperationException("Нельзя провести экологический досмотр танкера в море!", m_name, 305);
        }
        if (!m_hasDoubleHull && m_cargoWeight > 0)
        {
            throw PortOperationException("Гружёный однокорпусный танкер не прошёл экологический контроль!", m_name, 306);
        }
        m_inspectionCleared = true;
        return "[Экологический досмотр] Танкер \"" + m_name + "\": герметичность танков ("
            + m_cargoType + ") подтверждена.";
    }
}