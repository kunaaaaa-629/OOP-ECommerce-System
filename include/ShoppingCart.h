#ifndef SHOPPINGCART_H
#define SHOPPINGCART_H

#include <vector>
#include <string>
#include <iostream>
#include <algorithm>

#include "Product.h"
#include "ShoppingCartItem.h"
#include "PromotionManager.h"

// 购物车类
class ShoppingCart {
private:
    std::vector<ShoppingCartItem> items;

public:
    void addItem(const Product& product, int quantity);

    void removeItem(const std::string& productName);

    void modifyItemQuantity(const std::string& productName, int newQuantity);

    void displayCart(const PromotionManager& promoMgr) const;

    bool isEmpty() const;

    const std::vector<ShoppingCartItem>& getItems() const;

    void clearCart();
};

#endif