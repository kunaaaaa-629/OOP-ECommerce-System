#include "../include/ShoppingCartItem.h"

ShoppingCartItem::ShoppingCartItem(const Product& product, int quantity)
    : product(product), quantity(quantity) {}

Product ShoppingCartItem::getProduct() const {
    return product;
}

int ShoppingCartItem::getQuantity() const {
    return quantity;
}

void ShoppingCartItem::setQuantity(int newQuantity) {
    quantity = newQuantity;
}

void ShoppingCartItem::displayCartItem(const PromotionManager& promoMgr) const {

    const Product& p = product;

    const ProductDiscountPromotion* promo =
        promoMgr.getProductPromotion(p.getName());

    double unitPrice = p.getPrice();

    if (promo) {
        unitPrice = promo->getDiscountedPrice(unitPrice);
    }

    std::cout << "商品: " << p.getName()
              << " | 数量: " << quantity
              << " | 单价: $" << unitPrice
              << " | 小计: $" << unitPrice * quantity;

    if (promo) {
        std::cout << " [" << promo->getLabel() << "]";
    }

    std::cout << "\n";
}

double ShoppingCartItem::getSubtotal(const PromotionManager& promoMgr) const {

    const ProductDiscountPromotion* promo =
        promoMgr.getProductPromotion(product.getName());

    double unitPrice = product.getPrice();

    if (promo) {
        unitPrice = promo->getDiscountedPrice(unitPrice);
    }

    return unitPrice * quantity;
}