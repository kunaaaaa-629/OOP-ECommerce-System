#include "../include/OrderFullReductionPromotion.h"
#include <string>

OrderFullReductionPromotion::OrderFullReductionPromotion(double threshold,
                                                         double discountAmount,
                                                         std::time_t start,
                                                         std::time_t end)
    : Promotion("满减活动", start, end),
      threshold(threshold),
      discountAmount(discountAmount) {}

double OrderFullReductionPromotion::apply(double orderTotal) const {
    if (orderTotal >= threshold) {
        return discountAmount;
    }
    return 0.0;
}

std::string OrderFullReductionPromotion::getLabel() const {
    return "满" + std::to_string(int(threshold)) + "减" + std::to_string(int(discountAmount));
}