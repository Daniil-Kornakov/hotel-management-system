#include "regular_service.hpp"

#include <iostream>
#include <utility>

namespace hotel
{

    RegularService::RegularService()
        : RegularService{ "Дополнительная услуга", "штука", 0 }
    {
    }

    RegularService::RegularService(const std::string& name,
        const std::string& unit, int price)
        : BaseService{ name, unit, price }
    {
        std::cout << "Создан RegularService\n";
    }

    RegularService::RegularService(const RegularService& other,
        bool shareTariff)
        : BaseService{ other, shareTariff }
    {
        std::cout << "Копирование RegularService\n";
    }

    RegularService::RegularService(RegularService&& other) noexcept
        : BaseService{ std::move(other) }
    {
        std::cout << "Перемещение RegularService\n";
    }

    RegularService::~RegularService()
    {
        std::cout << "Уничтожен RegularService\n";
    }

    bool RegularService::IncludesInPrice(bool) const
    {
        return false;
    }

    std::unique_ptr<BaseService> RegularService::Clone() const
    {
        return std::make_unique<RegularService>(*this);
    }

    void RegularService::PrintInfo() const
    {
        BaseService::PrintInfo();

        std::cout << "Оплата: отдельно.\n";
    }

} // namespace hotel