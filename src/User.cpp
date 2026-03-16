#include "../include/User.h"

// User
User::User(const std::string& username, const std::string& password)
    : username(username), password(password) {}

User::~User() {}

std::string User::getUsername() const {
    return username;
}

std::string User::getPassword() const {
    return password;
}

void User::setPassword(const std::string& newPassword) {
    password = newPassword;
}

// Admin
Admin::Admin(const std::string& username, const std::string& password)
    : User(username, password) {}

void Admin::displayInfo() const {
    std::cout << "管理员: " << username << std::endl;
}

// Customer
Customer::Customer(const std::string& username,
                   const std::string& password,
                   const std::string& email,
                   const std::string& phone)
    : User(username, password), email(email), phone(phone) {}

ShoppingCart& Customer::getCart() {
    return cart;
}

std::vector<Order>& Customer::getOrders() {
    return orders;
}

void Customer::displayInfo() const {
    std::cout << "用户名: " << username
              << ", 邮箱: " << email
              << ", 电话号码: " << phone
              << std::endl;
}

void Customer::changePassword(const std::string& newPassword) {
    setPassword(newPassword);
    std::cout << "密码成功更改" << std::endl;
}