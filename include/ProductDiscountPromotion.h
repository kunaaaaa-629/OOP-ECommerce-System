#ifndef PRODUCTDISCOUNTPROMOTION_H
#define PRODUCTDISCOUNTPROMOTION_H

#include <string>
#include <ctime>
#include "Promotion.h"

// 商品折扣类
class ProductDiscountPromotion : public Promotion {
private:
    std::string productName;
    double discountRate; // 0.9 表示 9折

public:
    ProductDiscountPromotion(const std::string& productName,
                             double rate,
                             std::time_t start,
                             std::time_t end);

    std::string getProductName() const;

    double getDiscountedPrice(double price) const;

    double getRate() const;

    std::string getLabel() const override;
};

#endif