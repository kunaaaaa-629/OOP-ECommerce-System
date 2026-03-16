#ifndef ORDERFULLREDUCTIONPROMOTION_H
#define ORDERFULLREDUCTIONPROMOTION_H

#include <string>
#include <ctime>
#include "Promotion.h"

// 满减类
class OrderFullReductionPromotion : public Promotion {
private:
    double threshold;
    double discountAmount;

public:
    OrderFullReductionPromotion(double threshold,
                                double discountAmount,
                                std::time_t start,
                                std::time_t end);

    double apply(double orderTotal) const;

    std::string getLabel() const override;
};

#endif