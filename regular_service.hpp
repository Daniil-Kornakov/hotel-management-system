#pragma once

#include "service.hpp"

namespace hotel
{

    class RegularService : public BaseService
    {
    public:
        RegularService();

        RegularService(const std::string& name,
            const std::string& unit, int price);

        RegularService(const RegularService& other,
            bool shareTariff = false);

        RegularService(RegularService&& other) noexcept;

        RegularService& operator=(const RegularService& other) = default;
        RegularService& operator=(RegularService&& other) noexcept = default;

        ~RegularService() override;

        bool IncludesInPrice(bool isLuxuryRoom) const override;

        std::unique_ptr<BaseService> Clone() const override;

        void PrintInfo() const override;
    };

} // namespace hotel