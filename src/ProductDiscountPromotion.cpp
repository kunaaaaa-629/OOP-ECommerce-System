#include "../include/ProductDiscountPromotion.h"
#include <string>

ProductDiscountPromotion::ProductDiscountPromotion(const std::string& productName,
                                                     double rate,
                                                     std::time_t start,
                                                     std::time_t end)
    : Promotion("限时折扣", start, end),
      productName(productName),
      discountRate(rate) {}

std::string ProductDiscountPromotion::getProductName() const {
    return productName;
}

double ProductDiscountPromotion::getDiscountedPrice(double price) const {
    return price * discountRate;
}

double ProductDiscountPromotion::getRate() const {
    return discountRate;
}

std::string ProductDiscountPromotion::getLabel() const {
    return "限时" + std::to_string(int(discountRate * 10)) + "折";
}