#ifndef SYSTEM_H
#define SYSTEM_H

#include <vector>
#include <map>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>

#include "Product.h"
#include "User.h"
#include "ShoppingCart.h"
#include "Order.h"
#include "PromotionManager.h"

class System {
private:
    std::vector<Product> products;
    std::map<std::string, User*> users;

    Admin* admin = nullptr;
    Admin* currentAdmin;

    std::string currentUsername;

    PromotionManager promoMgr;

public:
    System();
    ~System();

    void loadUsersFromFile(const std::string& filename); 
    void saveUsersToFile(const std::string& filename); 
    void loadProductsFromFile(const std::string& filename); 
    void saveProductsToFile(const std::string& filename); 
    void saveCartToFile(const std::string& username); 
    void loadCartFromFile(const std::string& username); 
    void saveOrdersToFile(const std::string& username, const PromotionManager& promoMgr) const; 
    void loadOrdersFromFile(const std::string& username, const PromotionManager& promoMgr);

    void registerCustomer(const std::string& username,
                          const std::string& password,
                          const std::string& email,
                          const std::string& phone);

    bool login(const std::string& username, const std::string& password);

    void logout();

    bool isAdminLoggedIn() const;

    void changeCustomerPassword(const std::string& username, const std::string& newPassword);

    void addProduct(const std::string& category,
                    const std::string& name,
                    double price,
                    const std::string& description,
                    int stock);

    void modifyProduct(const std::string& name);

    void deleteProduct(const std::string& name);

    void displayProducts() const;

    void searchProducts(const std::string& keyword) const;

    void addToCart(const std::string& username,
                   const std::string& productName,
                   int quantity);

    void removeFromCart(const std::string& username,
                        const std::string& productName);

    void modifyCartItemQuantity(const std::string& username,
                                const std::string& productName,
                                int newQuantity);

    void displayCart(const std::string& username) const;

    void createOrder(const std::string& username,
                     const std::string& address);

    void displayOrders(const std::string& username) const;

    void modifyOrder(const std::string& username,
                     const std::string& orderId,
                     const std::string& newAddress,
                     bool cancelOrder = false);

    void deleteOrder(const std::string& username,
                     const std::string& orderId);

    void modifyOrderStatus(const std::string& orderId,
                           const std::string& newStatus);

    void createPromotion();
};

#endif