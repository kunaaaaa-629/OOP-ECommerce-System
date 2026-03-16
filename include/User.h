#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <iostream>

#include "ShoppingCart.h"
#include "Order.h"

// 用户基类
class User {
protected:
    std::string username;
    std::string password;

public:
    User(const std::string& username, const std::string& password);
    virtual ~User();

    std::string getUsername() const;
    std::string getPassword() const;

    void setPassword(const std::string& newPassword);

    virtual void displayInfo() const = 0;
};

// 管理员类
class Admin : public User {
public:
    Admin(const std::string& username, const std::string& password);

    void displayInfo() const override;
};

// 顾客类
class Customer : public User {
private:
    std::string email;
    std::string phone;

    ShoppingCart cart;
    std::vector<Order> orders;

public:
    Customer(const std::string& username,
             const std::string& password,
             const std::string& email,
             const std::string& phone);

    ShoppingCart& getCart();

    std::vector<Order>& getOrders();

    void displayInfo() const override;

    void changePassword(const std::string& newPassword);
};

#endif