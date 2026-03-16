# C++ E-Commerce System（C++ 网上购物系统）

本项目是一个基于C++ 面向对象程序设计（OOP）实现的控制台电商模拟系统。  
系统实现了用户管理、商品管理、购物车、订单系统以及促销策略，并通过 **文件持久化（File I/O）** 保存数据。

该项目主要用于演示面向对象设计思想以及简单电商系统的核心业务流程。

---

## 项目功能（Features）

系统主要包含以下功能：

- 用户注册与登录（User Registration & Login）
- 管理员商品管理（Admin Product Management）
- 商品浏览（Product Browsing）
- 购物车系统（Shopping Cart）
- 订单创建与管理（Order Management）
- 促销系统（Promotion System）
  - 折扣优惠（Discount Promotion）
  - 满减优惠（Full Reduction Promotion）
- 数据持久化（File-based Data Persistence）

---

## 项目结构（Project Structure）
OOP-ECOMMERCE-SYSTEM
│
├── src
|   ├── main.cpp                # 程序入口
|   ├── System.cpp              # 系统核心逻辑
|   ├── User.cpp                # 用户相关实现
|   ├── Product.cpp             # 商品类实现
|   ├── Order.cpp               # 订单类实现
|   ├── OrderItem.cpp           # 订单商品项
|   ├── ShoppingCart.cpp        # 购物车实现
|   ├── ShoppingCartItem.cpp    # 购物车商品项
|   ├── Promotion.cpp           # 促销基类
|   └── PromotionManager.cpp    # 促销管理

├── include # 头文件目录

├── data # 数据文件目录
│ ├── users.txt
│ └── products.txt

├── docs # 项目文档
│ └── system_design.md

├── README.md

└── .gitignore


---

## 系统主要模块（Main Modules）

系统主要由以下核心类组成：

User
 ├── Admin
 └── Customer

Product
 └── ProductDiscountPromotion


ShoppingCart
 └── ShoppingCartItem

Order
 ├── OrderFullReductionPromotion
 └── OrderItem

Promotion
 ├── DiscountPromotion
 └── FullReductionPromotion

System


### 模块说明

**User**

系统用户的基类，包含用户名和密码等基本信息。

**Admin**

管理员用户，可以进行商品管理，例如添加、修改或删除商品。

**Customer**

普通用户，可以浏览商品、加入购物车以及创建订单。

**Product**

表示系统中的商品信息，包括名称、价格、库存等。

**ShoppingCart**

购物车模块，用于存储用户选择的商品。

**Order**

订单模块，用于记录订单信息以及购买商品列表。

**Promotion**

促销策略模块，用于实现不同的优惠规则，例如折扣和满减。

---

## 使用技术（Technologies）

本项目主要使用以下技术实现：

- C++
- Object-Oriented Programming (OOP)
- STL (Standard Template Library)
- File I/O 数据持久化

---

## 编译与运行（How to Run）

### 编译程序

在项目根目录执行：

g++ src/*.cpp -Iinclude -std=c++17 -o system.exe


### 运行程序

Windows：

.\system.exe

Linux / Mac：

./system

---

## 项目说明

本项目为一个教学性质的电商系统模拟程序，主要用于练习：

- 面向对象程序设计
- 类与继承
- 多态
- 文件读写
- 简单系统架构设计

通过该项目可以更好地理解一个完整程序从 **用户系统 → 商品系统 → 购物车 → 订单系统** 的业务流程。