#include "service.hpp"
#include "service_order.hpp"

#include <iostream>
#include <limits>

namespace hotel
{

    Service::Service(const std::string& name,
        const std::string& unit,
        int price,
        ServiceType type)
        : m_name{ name }
        , m_unit{ unit }
        , m_price{ price }
        , m_type{ type }
    {
        if (m_price < 0)
        {
            std::cout << "Ошибка: цена не может быть отрицательной. "
                << "Установлена цена 0.\n";

            m_price = 0;
        }

        std::cout << "Создана услуга: " << m_name << '\n';
    }

    Service::~Service()
    {
        std::cout << "Уничтожена услуга: " << m_name << '\n';
    }

    int Service::CalculateCost(int quantity) const
    {
        if (quantity <= 0)
        {
            std::cout << "Ошибка: количество должно быть положительным.\n";
            return -1;
        }

        if (m_price > std::numeric_limits<int>::max() / quantity)
        {
            std::cout << "Ошибка: слишком большая стоимость.\n";
            return -1;
        }

        return m_price * quantity;
    }

    std::unique_ptr<ServiceOrder> Service::CreateOrder(
        std::shared_ptr<const Service> service, int quantity)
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

    std::string Service::GetName() const
    {
        return m_name;
    }

    std::string Service::GetUnit() const
    {
        return m_unit;
    }

    int Service::GetPrice() const
    {
        return m_price;
    }

    ServiceType Service::GetType() const
    {
        return m_type;
    }

    void Service::PrintInfo() const
    {
        std::cout << "Услуга: " << m_name
            << ", единица учёта: " << m_unit
            << ", цена: " << m_price << " руб.\n";
    }

} // namespace hotel