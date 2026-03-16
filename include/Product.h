#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>

// 前向声明（避免循环依赖）
class PromotionManager;
class ProductDiscountPromotion;

class Product {
private:
    std::string category;
    std::string name;
    double price;
    std::string description;
    int stock;

public:
    Product(const std::string& category,
            const std::string& name,
            double price,
            const std::string& description,
            int stock);

    std::string getCategory() const;
    std::string getName() const;
    double getPrice() const;
    std::string getDescription() const;
    int getStock() const;

    void setCategory(const std::string& newCategory);
    void setName(const std::string& newName);
    void setPrice(double newPrice);
    void setDescription(const std::string& newDescription);
    void setStock(int newStock);

    void displayProduct(const PromotionManager& promoMgr) const;
};

#endif