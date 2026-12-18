#include "breakfast_service.hpp"

#include <iostream>
#include <utility>

namespace hotel
{

    BreakfastService::BreakfastService()
        : BreakfastService{ 0 }
    {
    }

    BreakfastService::BreakfastService(int price)
        : BaseService{ "Завтрак", "порция", price }
    {
        std::cout << "Создан BreakfastService\n";
    }

    BreakfastService::BreakfastService(
        const BreakfastService& other, bool shareTariff)
        : BaseService{ other, shareTariff }
    {
        std::cout << "Копирование BreakfastService\n";
    }

    BreakfastService::BreakfastService(
        BreakfastService&& other) noexcept
        : BaseService{ std::move(other) }
    {
        std::cout << "Перемещение BreakfastService\n";
    }

    BreakfastService::~BreakfastService()
    {
        std::cout << "Уничтожен BreakfastService\n";
    }

    bool BreakfastService::IncludesInPrice(bool isLuxuryRoom) const
    {
        return isLuxuryRoom;
    }

    std::unique_ptr<BaseService> BreakfastService::Clone() const
    {
        return std::make_unique<BreakfastService>(*this);
    }

    void BreakfastService::PrintInfo() const
    {
        std::cout << FormatInfo()
            << ", для люкса включён в стоимость проживания.\n";
    }

} // namespace hotel