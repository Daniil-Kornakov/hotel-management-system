#pragma once

#include <memory>
#include <string>

namespace hotel
{

    class ServiceOrder;

    class BaseService
    {
    private:
        struct Tariff
        {
            int price;
        };

        std::string m_name;
        std::string m_unit;
        std::shared_ptr<Tariff> m_tariff;

        static int m_createdCount;

    protected:
        BaseService(const std::string& name,
            const std::string& unit, int price);

        BaseService(const BaseService& other,
            bool shareTariff = false);

        BaseService(BaseService&& other) noexcept;

        BaseService& operator=(const BaseService& other);
        BaseService& operator=(BaseService&& other) noexcept;

        std::string FormatInfo() const;

    public:
        virtual ~BaseService();

        int CalculateCost(int quantity) const;

        static std::unique_ptr<ServiceOrder> CreateOrder(
            std::shared_ptr<const BaseService> service,
            int quantity);

        std::string GetName() const;
        std::string GetUnit() const;
        int GetPrice() const;

        bool SetPrice(int price);

        static int GetCreatedCount();

        virtual bool IncludesInPrice(bool isLuxuryRoom) const = 0;
        virtual std::unique_ptr<BaseService> Clone() const = 0;

        virtual void PrintInfo() const;
    };

} // namespace hotel