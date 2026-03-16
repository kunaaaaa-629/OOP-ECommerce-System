#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <iostream>

#include "Product.h"
#include "PromotionManager.h"
#include "ProductDiscountPromotion.h"

// 订单项目类
class OrderItem {
private:
    Product product;
    int quantity;

public:
    OrderItem(const Product& product, int quantity);

    Product getProduct() const;

    int getQuantity() const;

    double getSubtotal(const PromotionManager& promoMgr) const;

    void displayOrderItem(const PromotionManager& promoMgr) const;
};

#endif