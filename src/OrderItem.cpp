#include "../include/OrderItem.h"

OrderItem::OrderItem(const Product& product, int quantity)
    : product(product), quantity(quantity) {}

Product OrderItem::getProduct() const {
    return product;
}

int OrderItem::getQuantity() const {
    return quantity;
}

double OrderItem::getSubtotal(const PromotionManager& promoMgr) const {

    const ProductDiscountPromotion* promo =
        promoMgr.getProductPromotion(product.getName());

    double unitPrice = product.getPrice();

    if (promo) {
        unitPrice = promo->getDiscountedPrice(unitPrice);
    }

    return unitPrice * quantity;
}

void OrderItem::displayOrderItem(const PromotionManager& promoMgr) const {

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

    std::cout << std::endl;
}