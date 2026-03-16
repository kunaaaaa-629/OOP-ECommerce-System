#ifndef SHOPPINGCARTITEM_H
#define SHOPPINGCARTITEM_H

#include <iostream>
#include "Product.h"
#include "PromotionManager.h"
#include "ProductDiscountPromotion.h"

// 购物车项目类：表示购物车中的一件商品
class ShoppingCartItem {
private:
    Product product;
    int quantity;

public:
    ShoppingCartItem(const Product& product, int quantity);

    Product getProduct() const;

    int getQuantity() const;

    void setQuantity(int newQuantity);

    void displayCartItem(const PromotionManager& promoMgr) const;

    double getSubtotal(const PromotionManager& promoMgr) const;
};

#endif