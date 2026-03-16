#ifndef PROMOTIONMANAGER_H
#define PROMOTIONMANAGER_H

#include <vector>
#include <string>
#include <algorithm>

class ProductDiscountPromotion;
class OrderFullReductionPromotion;

// 活动管理类
class PromotionManager {
private:
    std::vector<ProductDiscountPromotion> productPromotions;
    std::vector<OrderFullReductionPromotion> orderPromotions;

public:
    void addProductPromotion(const ProductDiscountPromotion& promo);

    void addOrderPromotion(const OrderFullReductionPromotion& promo);

    const ProductDiscountPromotion* getProductPromotion(const std::string& productName) const;

    double getOrderDiscount(double orderTotal) const;

    const std::vector<ProductDiscountPromotion>& getProductPromotions() const;
};

#endif