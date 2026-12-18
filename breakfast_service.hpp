#pragma once

#include "service.hpp"

namespace hotel
{

    class BreakfastService final : public BaseService
    {
    public:
        BreakfastService();

        explicit BreakfastService(int price);

        BreakfastService(const BreakfastService& other,
            bool shareTariff = false);

        BreakfastService(BreakfastService&& other) noexcept;

        BreakfastService& operator=(const BreakfastService& other) = default;
        BreakfastService& operator=(BreakfastService&& other) noexcept = default;

        ~BreakfastService() override;

        bool IncludesInPrice(bool isLuxuryRoom) const override;

        std::unique_ptr<BaseService> Clone() const override;

        void PrintInfo() const override;
    };

} // namespace hotel