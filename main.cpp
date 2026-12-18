#include "booking.hpp"
#include "regular_service.hpp"
#include "breakfast_service.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << "Лабораторная работа N 4. Часть 1\n";
    std::cout << "Система управления гостиницей\n";

    auto parking = std::make_shared<hotel::RegularService>(
        "Парковка", "сутки", 300);

    auto breakfast = std::make_shared<hotel::BreakfastService>(500);

    std::cout << "\nОсновной сценарий:\n";

    {
        hotel::Booking booking(1, true);

        booking.PrintInfo();

        booking.StartStay();
        booking.AddService(parking, 3);
        booking.AddService(parking, 0);
        booking.AddService(breakfast, 1);

        parking->SetPrice(400);
        std::cout << "Новая цена парковки: "
            << parking->GetPrice() << " руб.\n";

        booking.FinishStay();
        booking.PrintInfo();

        booking.AddService(parking, 1);
    }

    std::cout << "\nБронирование стандартного номера:\n";

    {
        hotel::Booking booking(2, false);

        booking.StartStay();
        booking.AddService(breakfast, 1);
        booking.FinishStay();
        booking.PrintInfo();
    }

    std::cout << "\nПолиморфизм и виртуальный деструктор:\n";

    {
        std::unique_ptr<hotel::BaseService> services[] =
        {
            std::make_unique<hotel::RegularService>(
                "Стирка", "вещь", 200),

            std::make_unique<hotel::BreakfastService>(500)
        };

        for (const auto& service : services)
        {
            service->PrintInfo();
        }

        std::cout << "Уничтожение объектов через базовый тип:\n";
    }

    std::cout << "\nПоверхностное копирование:\n";

    hotel::RegularService original("Парковка", "сутки", 300);
    hotel::RegularService shallowCopy(original, true);

    shallowCopy.SetPrice(400);

    std::cout << "Оригинал: " << original.GetPrice() << '\n';
    std::cout << "Копия: " << shallowCopy.GetPrice() << '\n';

    std::cout << "\nГлубокое копирование:\n";

    hotel::RegularService deepCopy(original);

    deepCopy.SetPrice(500);

    std::cout << "Оригинал: " << original.GetPrice() << '\n';
    std::cout << "Копия: " << deepCopy.GetPrice() << '\n';

    std::cout << "\nКлонирование:\n";

    std::unique_ptr<hotel::BaseService> clone = original.Clone();

    clone->SetPrice(600);

    std::cout << "Оригинал: " << original.GetPrice() << '\n';
    std::cout << "Клон: " << clone->GetPrice() << '\n';

    std::cout << "\nКонструктор по умолчанию и присваивание:\n";

    hotel::RegularService assigned;

    (assigned = original).SetPrice(700);

    std::cout << "Оригинал: " << original.GetPrice() << '\n';
    std::cout << "Присвоенный объект: " << assigned.GetPrice() << '\n';

    std::cout << "\nСамоприсваивание:\n";

    assigned = assigned;
    assigned.PrintInfo();

    std::cout << "\nПеремещение:\n";

    hotel::RegularService moved(std::move(assigned));

    moved.PrintInfo();

    std::cout << "\nПеремещающее присваивание:\n";

    assigned = std::move(moved);

    assigned.PrintInfo();

    std::cout << "\nРабота со строками:\n";

    std::string name = parking->GetName();
    std::string unit = parking->GetUnit();

    std::string description = name + " (" + unit + ")";

    std::cout << "Конкатенация: " << description << '\n';

    auto position = description.find(unit);

    if (position != std::string::npos)
    {
        std::cout << "Позиция подстроки: " << position << '\n';

        std::cout << "Подстрока: "
            << description.substr(position, unit.size()) << '\n';
    }

    std::cout << "Совпадение названия: "
        << (name == "Парковка" ? "да" : "нет") << '\n';

    std::cout << "\nСтатический счётчик:\n";

    std::cout << "Всего создано объектов услуг: "
        << hotel::BaseService::GetCreatedCount() << '\n';

    std::cout << "\nКонец демонстрации.\n";

    return 0;
}