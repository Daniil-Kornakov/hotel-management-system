#include "service.hpp"
#include "service_order.hpp"

#include <iostream>
#include <limits>
#include <utility>

namespace hotel
{

    int BaseService::m_createdCount = 0;

    BaseService::BaseService(const std::string& name,
        const std::string& unit, int price)
        : m_name{ name }
        , m_unit{ unit }
        , m_tariff{ std::make_shared<Tariff>(
            Tariff{ price < 0 ? 0 : price }) }
    {
        if (price < 0)
        {
            std::cout << "Ошибка: цена не может быть отрицательной. "
                << "Установлена цена 0.\n";
        }

        ++m_createdCount;

        std::cout << "Создан BaseService: " << m_name << '\n';
    }

    BaseService::BaseService(const BaseService& other,
        bool shareTariff)
        : m_name{ other.m_name }
        , m_unit{ other.m_unit }
        , m_tariff{ shareTariff
            ? other.m_tariff
            : std::make_shared<Tariff>(Tariff{ other.GetPrice() }) }
    {
        ++m_createdCount;

        std::cout << "Копирование BaseService: "
            << m_name << '\n';
    }

    BaseService::BaseService(BaseService&& other) noexcept
        : m_name{ std::move(other.m_name) }
        , m_unit{ std::move(other.m_unit) }
        , m_tariff{ std::move(other.m_tariff) }
    {
        ++m_createdCount;

        std::cout << "Перемещение BaseService: "
            << m_name << '\n';
    }

    BaseService& BaseService::operator=(const BaseService& other)
    {
        if (this != &other)
        {
            m_name = other.m_name;
            m_unit = other.m_unit;

            m_tariff = std::make_shared<Tariff>(
                Tariff{ other.GetPrice() });
        }

        return *this;
    }

    BaseService& BaseService::operator=(BaseService&& other) noexcept
    {
        if (this != &other)
        {
            m_name = std::move(other.m_name);
            m_unit = std::move(other.m_unit);
            m_tariff = std::move(other.m_tariff);
        }

        return *this;
    }

    BaseService::~BaseService()
    {
        std::cout << "Уничтожен BaseService: "
            << m_name << '\n';
    }

    int BaseService::CalculateCost(int quantity) const
    {
        if (quantity <= 0)
        {
            std::cout << "Ошибка: количество должно быть положительным.\n";
            return -1;
        }

        if (GetPrice() > std::numeric_limits<int>::max() / quantity)
        {
            std::cout << "Ошибка: слишком большая стоимость.\n";
            return -1;
        }

        return GetPrice() * quantity;
    }

    std::unique_ptr<ServiceOrder> BaseService::CreateOrder(
        std::shared_ptr<const BaseService> service, int quantity)
    {
        if (!service)
        {
            std::cout << "Ошибка: услуга не передана.\n";
            return nullptr;
        }

        if (service->CalculateCost(quantity) < 0)
        {
            return nullptr;
        }

        return std::make_unique<ServiceOrder>(service, quantity);
    }

    std::string BaseService::GetName() const
    {
        return m_name;
    }

    std::string BaseService::GetUnit() const
    {
        return m_unit;
    }

    int BaseService::GetPrice() const
    {
        return m_tariff ? m_tariff->price : 0;
    }

    bool BaseService::SetPrice(int price)
    {
        if (price < 0)
        {
            std::cout << "Ошибка: цена не может быть отрицательной.\n";
            return false;
        }

        if (!m_tariff)
        {
            m_tariff = std::make_shared<Tariff>(Tariff{ price });
        }
        else
        {
            m_tariff->price = price;
        }

        return true;
    }

    int BaseService::GetCreatedCount()
    {
        return m_createdCount;
    }

    std::string BaseService::FormatInfo() const
    {
        return "Услуга: " + m_name
            + ", единица учёта: " + m_unit
            + ", цена: " + std::to_string(GetPrice()) + " руб.";
    }

    void BaseService::PrintInfo() const
    {
        std::cout << FormatInfo() << '\n';
    }

} // namespace hotel