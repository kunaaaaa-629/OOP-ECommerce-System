# 系统设计说明（System Design）

本系统模拟一个简单的电商平台，主要包括用户系统、商品系统、购物车系统以及订单系统。

---

## 系统类结构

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

---

## 类功能说明

### User

用户基类，包含系统用户的基本信息，例如用户名和密码。

### Admin

管理员类，继承自 User。  
管理员可以进行商品管理，例如添加商品、修改商品信息以及管理库存。

### Customer

普通用户类，继承自 User。  
顾客可以浏览商品、加入购物车并创建订单。

### Product

商品类，用于存储商品信息，例如：

- 商品名称
- 商品价格
- 商品库存
- 商品描述

### ShoppingCart

购物车类，用于存储用户选择的商品以及对应数量。

### Order

订单类，用于记录用户下单后的订单信息。

### Promotion

促销策略类，用于实现系统中的优惠策略，例如：

- 折扣优惠
- 满减优惠

### System

系统核心类，负责管理用户、商品、购物车以及订单等模块。