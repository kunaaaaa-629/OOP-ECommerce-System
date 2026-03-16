#include "../include/Product.h"
#include "../include/PromotionManager.h"   // 因为用了 PromotionManager
#include "../include/ProductDiscountPromotion.h"

Product::Product(const std::string& category,
                 const std::string& name,
                 double price,
                 const std::string& description,
                 int stock)
    : category(category),
      name(name),
      price(price),
      description(description),
      stock(stock) {}

std::string Product::getCategory() const {
    return category;
}

std::string Product::getName() const {
    return name;
}

double Product::getPrice() const {
    return price;
}

std::string Product::getDescription() const {
    return description;
}

int Product::getStock() const {
    return stock;
}

void Product::setCategory(const std::string& newCategory) {
    category = newCategory;
}

void Product::setName(const std::string& newName) {
    name = newName;
}

void Product::setPrice(double newPrice) {
    price = newPrice;
}

void Product::setDescription(const std::string& newDescription) {
    description = newDescription;
}

void Product::setStock(int newStock) {
    stock = newStock;
}

void Product::displayProduct(const PromotionManager& promoMgr) const {

    const ProductDiscountPromotion* promo = promoMgr.getProductPromotion(name);
    double showPrice = price;

    std::cout << "类别: " << category
              << ", 商品名称: " << name;

    if (promo) {
        showPrice = promo->getDiscountedPrice(price);
        std::cout << " [促销: " << promo->getLabel() << "]";
    }

    std::cout << ", 单价: $" << showPrice
              << ", 描述: " << description
              << ", 库存: " << stock << "\n";
}