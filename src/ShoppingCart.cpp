#include "../include/ShoppingCart.h"

void ShoppingCart::addItem(const Product& product, int quantity) {
    for (auto& item : items) {
        if (item.getProduct().getName() == product.getName()) {
            std::cout << "商品已经存在于购物车，请添加数量...\n";
            item.setQuantity(item.getQuantity() + quantity);
            return;
        }
    }

    items.emplace_back(product, quantity);
}

void ShoppingCart::removeItem(const std::string& productName) {

    auto it = std::remove_if(items.begin(), items.end(),
        [&productName](const ShoppingCartItem& item) {
            return item.getProduct().getName() == productName;
        });

    if (it != items.end()) {
        items.erase(it, items.end());
        std::cout << "商品已经从购物车中删除\n";
    }
    else {
        std::cout << "购物车中未找到该商品\n";
    }
}

void ShoppingCart::modifyItemQuantity(const std::string& productName, int newQuantity) {

    for (auto& item : items) {

        if (item.getProduct().getName() == productName) {

            if (newQuantity == 0) {

                char confirm;
                std::cout << "数量为0，是否需要将商品从购物车中移除？(y/n): ";
                std::cin >> confirm;

                if (confirm == 'y' || confirm == 'Y') {
                    removeItem(productName);
                }
                else {
                    std::cout << "保持原数量\n";
                }

            }
            else {

                item.setQuantity(newQuantity);
                std::cout << "数量已成功更新\n";

            }

            return;
        }
    }

    std::cout << "未在购物车中找到该商品\n";
}

void ShoppingCart::displayCart(const PromotionManager& promoMgr) const {

    if (items.empty()) {
        std::cout << "您的购物车为空。\n";
        return;
    }

    double subtotal = 0;
    int totalQuantity = 0;

    std::cout << "---  购物车内容 ---\n";

    for (const auto& item : items) {

        item.displayCartItem(promoMgr);

        subtotal += item.getSubtotal(promoMgr);

        totalQuantity += item.getQuantity();

    }

    double fullDiscount = promoMgr.getOrderDiscount(subtotal);

    double finalTotal = subtotal - fullDiscount;

    std::cout << "总数量: " << totalQuantity << "\n";
    std::cout << "小计金额: $" << subtotal << "\n";
    std::cout << "满减优惠: -$" << fullDiscount << "\n";
    std::cout << "应付总价: $" << finalTotal << "\n";
}

bool ShoppingCart::isEmpty() const {
    return items.empty();
}

const std::vector<ShoppingCartItem>& ShoppingCart::getItems() const {
    return items;
}

void ShoppingCart::clearCart() {
    items.clear();
}