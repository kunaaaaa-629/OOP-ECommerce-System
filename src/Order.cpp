#include "../include/Order.h"

Order::Order(const std::string& orderId,
             const std::vector<OrderItem>& items,
             const std::string& address,
             const PromotionManager& promoMgr)
    : orderId(orderId),
      items(items),
      address(address),
      status("待发货"),
      createTime(std::time(nullptr)) {

    totalAmount = 0;

    for (const auto& item : items) {
        totalAmount += item.getSubtotal(promoMgr);
    }
}

std::string Order::getOrderId() const {
    return orderId;
}

std::string Order::getStatus() const {
    return status;
}

void Order::setStatus(const std::string& newStatus) {
    status = newStatus;
}

std::string Order::getAddress() const {
    return address;
}

void Order::setAddress(const std::string& newAddress) {
    address = newAddress;
}

double Order::getTotalAmount() const {
    return totalAmount;
}

std::time_t Order::getCreateTime() const {
    return createTime;
}

const std::vector<OrderItem>& Order::getItems() const {
    return items;
}

void Order::setCreateTime(std::time_t t) {
    createTime = t;
}

void Order::displayOrder(const PromotionManager& promoMgr) const {

    std::cout << "\n订单号: " << orderId
              << "\n订单状态: " << status
              << "\n送货地址: " << address
              << "\n创建时间: " << std::ctime(&createTime);

    double subtotal = 0;

    for (const auto& item : items) {

        item.displayOrderItem(promoMgr);

        subtotal += item.getSubtotal(promoMgr);
    }

    double fullDiscount = promoMgr.getOrderDiscount(subtotal);

    double finalTotal = subtotal - fullDiscount;

    std::cout << "订单小计: $" << subtotal << "\n";
    std::cout << "满减优惠: -$" << fullDiscount << "\n";
    std::cout << "最终总价: $" << finalTotal << "\n";
}