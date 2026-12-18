#pragma once

#include "service.hpp"

#include <memory>
#include <string>

namespace hotel
{

    class ServiceOrder
    {
    private:
        std::weak_ptr<const BaseService> m_service;
        std::string m_serviceName;
        int m_quantity;
        int m_unitPrice;

    public:
        ServiceOrder(std::shared_ptr<const BaseService> service, int quantity);
        ~ServiceOrder();

        bool AddQuantity(int quantity);
        int CalculateCost() const;

        void PrintInfo() const;
    };

} // namespace hotel