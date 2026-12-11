#include "booking.hpp"
#include "service.hpp"

#include <iostream>
#include <memory>
#include <utility>
#include <vector>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << "Лабораторная работа N 3. Часть 2\n";
    std::cout << "Система управления гостиницей\n";

    auto parking = std::make_shared<hotel::Service>(
        "Парковка", "сутки", 300,
        hotel::ServiceType::eParking);

    auto breakfast = std::make_shared<hotel::Service>(
        "Завтрак", "порция", 500,
        hotel::ServiceType::eBreakfast);

    std::cout << "\nОсновной сценарий:\n";

    {
        hotel::Booking booking(1, true);

        booking.PrintInfo();

        booking.StartStay();
        booking.AddService(parking, 3);
        booking.AddService(parking, 0);
        booking.AddService(breakfast, 1);

        booking.FinishStay();
        booking.PrintInfo();
    }

    std::cout << "\nБронирование и его заказ уничтожены."
        << "\nУслуга продолжает существовать:\n";

    parking->PrintInfo();

    std::cout << "\nЕдиноличное владение: unique_ptr\n";

    {
        auto laundry = std::make_unique<hotel::Service>(
            "Стирка", "вещь", 200,
            hotel::ServiceType::eLaundry);

        laundry->PrintInfo();

        auto owner = std::move(laundry);

        std::cout << "Исходный указатель пуст: "
            << (laundry ? "нет" : "да") << '\n';

        std::cout << "Новый владелец использует услугу:\n";
        owner->PrintInfo();

        std::cout << "Выходим из блока unique_ptr.\n";
    }

    std::cout << "\nСовместное владение: shared_ptr\n";

    std::weak_ptr<const hotel::Service> observer;
    std::unique_ptr<hotel::ServiceOrder> observedOrder;

    {
        auto service = std::make_shared<hotel::Service>(
            "Стирка", "вещь", 200,
            hotel::ServiceType::eLaundry);

        observer = service;
        observedOrder = hotel::Service::CreateOrder(service, 2);

        std::cout << "Владельцев после создания: "
            << service.use_count() << '\n';

        {
            auto secondOwner = service;

            std::cout << "Владельцев после копирования: "
                << service.use_count() << '\n';

            secondOwner->PrintInfo();
        }

        std::cout << "Владельцев после уничтожения копии: "
            << service.use_count() << '\n';

        std::cout << "\nПроверка weak_ptr при живой услуге:\n";

        if (auto locked = observer.lock())
        {
            std::cout << "Услуга доступна:\n";
            locked->PrintInfo();
        }
        else
        {
            std::cout << "Услуга недоступна.\n";
        }

        std::cout << "Выходим из блока последнего владельца.\n";
    }

    std::cout << "\nПроверка weak_ptr после уничтожения услуги:\n";

    if (auto locked = observer.lock())
    {
        locked->PrintInfo();
    }
    else
    {
        std::cout << "lock() вернул пустой указатель.\n";
    }

    if (observedOrder)
    {
        observedOrder->PrintInfo();
    }

    std::cout << "Освобождаем оставшийся заказ.\n";
    observedOrder.reset();

    std::cout << "\nДинамический массив объектов: vector\n";

    {
        auto services =
            std::make_unique<std::vector<hotel::Service>>();

        services->reserve(2);

        services->emplace_back(
            "Парковка", "сутки", 300,
            hotel::ServiceType::eParking);

        services->emplace_back(
            "Стирка", "вещь", 200,
            hotel::ServiceType::eLaundry);

        for (std::size_t i = 0; i < services->size(); ++i)
        {
            (*services)[i].PrintInfo();
        }

        std::cout << "Выходим из блока массива объектов.\n";
    }

    std::cout << "\nМассив динамических объектов:\n";

    {
        auto servicePointers =
            std::make_unique<std::unique_ptr<hotel::Service>[]>(2);

        servicePointers[0] = std::make_unique<hotel::Service>(
            "Парковка", "сутки", 300,
            hotel::ServiceType::eParking);

        servicePointers[1] = std::make_unique<hotel::Service>(
            "Стирка", "вещь", 200,
            hotel::ServiceType::eLaundry);

        for (int i = 0; i < 2; ++i)
        {
            servicePointers[i]->PrintInfo();
        }

        std::cout << "Выходим из блока массива указателей.\n";
    }

    std::cout << "\nКонец демонстрации."
        << "\nОсвобождаются оставшиеся услуги:\n";

    return 0;
}