#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>
#include <ctime>
#include <iostream>

#include "OrderItem.h"
#include "PromotionManager.h"

// 订单类
class Order {
private:
    std::string orderId;
    std::vector<OrderItem> items;

    std::string status; // "待发货"、"已发货"、"已签收"
    std::string address;

    double totalAmount;

    std::time_t createTime;

public:
    Order(const std::string& orderId,
          const std::vector<OrderItem>& items,
          const std::string& address,
          const PromotionManager& promoMgr);

    std::string getOrderId() const;

    std::string getStatus() const;

    void setStatus(const std::string& newStatus);

    std::string getAddress() const;

    void setAddress(const std::string& newAddress);

    double getTotalAmount() const;

    std::time_t getCreateTime() const;

    const std::vector<OrderItem>& getItems() const;

    void setCreateTime(std::time_t t);

    void displayOrder(const PromotionManager& promoMgr) const;
};

#endif