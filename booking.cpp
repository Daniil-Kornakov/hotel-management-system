#include "booking.hpp"

#include <iostream>
#include <limits>
#include <utility>

namespace hotel
{

    Booking::Booking(int id, bool isluxuryroom)
        : m_id{ id }
        , m_isluxuryroom{ isluxuryroom }
        , m_status{ Status::eConfirmed }
    {
        std::cout << "Создано бронирование N " << m_id << '\n';
    }

    Booking::~Booking()
    {
        std::cout << "Уничтожается бронирование N " << m_id << '\n';
    }

    bool Booking::StartStay()
    {
        if (m_status != Status::eConfirmed)
        {
            std::cout << "Ошибка: начать проживание можно только "
                << "по подтверждённому бронированию.\n";

            return false;
        }

        m_status = Status::eStaying;

        std::cout << "Начато проживание по бронированию N "
            << m_id << '\n';

        return true;
    }

    bool Booking::FinishStay()
    {
        if (m_status != Status::eStaying)
        {
            std::cout << "Ошибка: завершить можно только "
                << "начатое проживание.\n";

            return false;
        }

        m_status = Status::eCompleted;

        std::cout << "Завершено проживание по бронированию N "
            << m_id << '\n';

        return true;
    }

    bool Booking::Cancel()
    {
        if (m_status != Status::eConfirmed)
        {
            std::cout << "Ошибка: отменить можно только "
                << "подтверждённое бронирование.\n";

            return false;
        }

        m_status = Status::eCancelled;

        std::cout << "Отменено бронирование N " << m_id << '\n';

        return true;
    }

    int Booking::CalculateServicesCost() const
    {
        int total = 0;

        for (std::size_t i = 0; i < m_orders.size(); ++i)
        {
            total += m_orders[i]->CalculateCost();
        }

        return total;
    }

    void Booking::PrintInfo() const
    {
        std::cout << "\nБронирование N " << m_id << '\n';

        std::cout << "Категория номера: "
            << (m_isluxuryroom ? "люкс" : "стандарт") << '\n';

        std::cout << "Состояние: ";

        switch (m_status)
        {
        case Status::eConfirmed:
            std::cout << "подтверждено";
            break;

        case Status::eStaying:
            std::cout << "проживание";
            break;

        case Status::eCompleted:
            std::cout << "завершено";
            break;

        case Status::eCancelled:
            std::cout << "отменено";
            break;
        }

        std::cout << '\n';

        if (m_orders.empty())
        {
            std::cout << "Заказанных услуг нет.\n";
        }
        else
        {
            for (std::size_t i = 0; i < m_orders.size(); ++i)
            {
                m_orders[i]->PrintInfo();
            }
        }

        std::cout << "Общая стоимость услуг: "
            << CalculateServicesCost() << " руб.\n";
    }

    bool Booking::AddService(
        std::shared_ptr<const Service> service, int quantity)
    {
        if (!service)
        {
            std::cout << "Ошибка: услуга не передана.\n";
            return false;
        }

        if (m_status != Status::eStaying)
        {
            std::cout << "Ошибка: услуги можно добавлять "
                << "только во время проживания.\n";

            return false;
        }

        const int cost = service->CalculateCost(quantity);

        if (cost < 0)
        {
            return false;
        }

        if (m_isluxuryroom &&
            service->GetType() == ServiceType::eBreakfast)
        {
            std::cout << "Завтрак уже включён в стоимость люкса. "
                << "Платный заказ не оформлен.\n";

            return false;
        }

        const int total = CalculateServicesCost();

        if (cost > std::numeric_limits<int>::max() - total)
        {
            std::cout << "Ошибка: слишком большая "
                << "общая стоимость услуг.\n";

            return false;
        }

        std::unique_ptr<ServiceOrder> order =
            Service::CreateOrder(service, quantity);

        if (!order)
        {
            return false;
        }

        m_orders.push_back(std::move(order));

        std::cout << "Услуга добавлена к бронированию N "
            << m_id << '\n';

        return true;
    }

} // namespace hotel