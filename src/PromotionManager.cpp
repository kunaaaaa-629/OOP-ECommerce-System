#include "../include/PromotionManager.h"
#include "../include/ProductDiscountPromotion.h"
#include "../include/OrderFullReductionPromotion.h"

void PromotionManager::addProductPromotion(const ProductDiscountPromotion& promo) {
    productPromotions.push_back(promo);
}

void PromotionManager::addOrderPromotion(const OrderFullReductionPromotion& promo) {
    orderPromotions.push_back(promo);
}

const ProductDiscountPromotion* PromotionManager::getProductPromotion(const std::string& productName) const {
    for (const auto& promo : productPromotions) {
        if (promo.isValid() && promo.getProductName() == productName) {
            return &promo;
        }
    }
    return nullptr;
}

double PromotionManager::getOrderDiscount(double orderTotal) const {
    double maxDiscount = 0;

    for (const auto& promo : orderPromotions) {
        if (promo.isValid()) {
            maxDiscount = std::max(maxDiscount, promo.apply(orderTotal));
        }
    }

    return maxDiscount;
}

const std::vector<ProductDiscountPromotion>& PromotionManager::getProductPromotions() const {
    return productPromotions;
}