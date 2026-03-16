#include "../include/System.h"
#include "../include/OrderFullReductionPromotion.h"


System::System() : currentAdmin(nullptr) {
    loadUsersFromFile("C:/Users/11452/Desktop/OOP-ECommerce-System/data/users.txt");
    loadProductsFromFile("C:/Users/11452/Desktop/OOP-ECommerce-System/data/products.txt");

    if (!admin) {
        admin = new Admin("admin", "admin123");
        users[admin->getUsername()] = admin;
        saveUsersToFile("C:/Users/11452/Desktop/OOP-ECommerce-System/data/users.txt");
    }
}

System::~System() {
    for (auto& pair : users) {
        delete pair.second;
    }
}

void System::registerCustomer(const std::string& username,
                              const std::string& password,
                              const std::string& email,
                              const std::string& phone) {

    if (users.find(username) == users.end()) {
        Customer* customer = new Customer(username, password, email, phone);
        users[username] = customer;

        saveUsersToFile("C:/Users/11452/Desktop/OOP-ECommerce-System/data/users.txt");

        std::cout << "已成功注册！" << std::endl;
    }
    else {
        std::cout << "用户名已存在，请换一个吧!" << std::endl;
    }
}


bool System::login(const std::string& username, const std::string& password) {

    if (users.find(username) != users.end()) {

        User* user = users[username];

        if (user->getUsername() == username && user->getPassword() == password) {

            std::cout << "已成功登录" << std::endl;

            Admin* adminUser = dynamic_cast<Admin*>(user);

            if (adminUser) {
                currentAdmin = adminUser;
            }
            else {
                currentUsername = username;
                loadCartFromFile(username);
                loadOrdersFromFile(username, promoMgr);
            }

            return true;
        }
    }

    std::cout << "登陆失败! 用户名或密码错误。" << std::endl;
    return false;
}

void System::logout() {
    currentAdmin = nullptr;
    currentUsername.clear();
    std::cout << "已成功退出登录!" << std::endl;
}

bool System::isAdminLoggedIn() const {
    return currentAdmin != nullptr;
}

void System::changeCustomerPassword(const std::string& username,
                                    const std::string& newPassword) {

    if (users.find(username) != users.end()) {

        Customer* customer = dynamic_cast<Customer*>(users[username]);

        if (customer) {
            customer->changePassword(newPassword);
        }
        else {
            std::cout << "只有顾客可以更改密码哦!" << std::endl;
        }
    }
    else {
        std::cout << "未找到用户!" << std::endl;
    }
}

void System::addProduct(const std::string& category,
                        const std::string& name,
                        double price,
                        const std::string& description,
                        int stock) {

    if (!isAdminLoggedIn()) {
        std::cout << "拒绝添加! 只有管理员可以添加商品." << std::endl;
        return;
    }

    products.emplace_back(category, name, price, description, stock);

    std::cout << "商品已成功添加!" << std::endl;

    saveProductsToFile("C:/Users/11452/Desktop/OOP-ECommerce-System/data/products.txt");
}

    // 修改已存在商品 (管理员专用)
    void System::modifyProduct(const std::string& name) {
        if (!isAdminLoggedIn()) {
            std::cout << "拒绝修改! 只有管理员可以修改商品." << std::endl;
            return;
        }
        for (auto& product : products) {
            if (product.getName() == name) {
                std::string newCategory, newName, newDescription;
                double newPrice;
                int newStock;

                std::cout << "输入新的商品类别: ";
                std::cin >> newCategory;
                std::cout << "输入新的商品名称: ";
                std::cin >> newName;
                std::cout << "输入新的商品价格: ";
                std::cin >> newPrice;
                std::cout << "输入新的描述: ";
                std::cin.ignore();
                std::getline(std::cin, newDescription);
                std::cout << "输入新的库存: ";
                std::cin >> newStock;

                product.setCategory(newCategory);
                product.setName(newName);
                product.setPrice(newPrice);
                product.setDescription(newDescription);
                product.setStock(newStock);

                std::cout << "商品已成功修改!" << std::endl;
                saveProductsToFile("C:/Users/11452/Desktop/OOP-ECommerce-System/data/products.txt");
                return;
            }
        }
        std::cout << "未找到该商品!" << std::endl;
        

    }

    // 删除商品 (管理员专用)
    void System::deleteProduct(const std::string& name) {
        if (!isAdminLoggedIn()) {
            std::cout << "拒绝删除! 只有管理员可以删除商品." << std::endl;
            return;
        }
        auto it = std::remove_if(products.begin(), products.end(),
                                 [&name](const Product& product) {
                                     return product.getName() == name;
                                 });
        if (it != products.end()) {
            products.erase(it, products.end());
            std::cout << "商品已成功删除!" << std::endl;
        } else {
            std::cout << "未找到该商品!" << std::endl;
        }
        saveProductsToFile("C:/Users/11452/Desktop/OOP-ECommerce-System/data/products.txt");

    }

void System::modifyCartItemQuantity(const std::string& username, const std::string& productName, int newQuantity) {
    if (currentUsername.empty()) {
    std::cout << "请登陆后操作购物车!\n";
    return;
}
if (currentUsername != username) {
    std::cout << "你只能操作你自己的购物车!\n";
    return;
}

	if (users.find(username) != users.end()) {
        Customer* customer = dynamic_cast<Customer*>(users[username]);
        if (customer) {
            customer->getCart().modifyItemQuantity(productName, newQuantity);
            saveCartToFile(currentUsername);

        } else {
            std::cout << "只有顾客有购物车.\n";
        }
    } else {
        std::cout << "未找到该用户.\n";
    }
}

void System::displayProducts() const {

    if (products.empty()) {
        std::cout << "暂无可购买商品!" << std::endl;
        return;
    }

    for (const auto& product : products) {
        product.displayProduct(promoMgr);
    }
}

void System::searchProducts(const std::string& keyword) const {

    bool found = false;

    for (const auto& product : products) {

        if (product.getName().find(keyword) != std::string::npos ||
            product.getCategory().find(keyword) != std::string::npos ||
            product.getDescription().find(keyword) != std::string::npos) {

            product.displayProduct(promoMgr);

            found = true;
        }
    }

    if (!found) {
        std::cout << "暂无商品与输入相符合!" << std::endl;
    }
}

void System::addToCart(const std::string& username, const std::string& productName, int quantity) {
    if (currentUsername.empty()) {
    std::cout << "请登陆后操作购物车!\n";
    return;
}
if (currentUsername != username) {
    std::cout << "你只能操作你自己的购物车!\n";
    return;
}

	if (users.find(username) != users.end()) {
        Customer* customer = dynamic_cast<Customer*>(users[username]);
        if (customer) {
            for (const auto& product : products) {
                if (product.getName() == productName) {
                	for (const auto& product : products) {
    if (product.getName() == productName) {
        // 这里新增库存检查：
        if (quantity > product.getStock()) {
            std::cout << "无法添加到购物车: 添加数量超过最大库存 (" 
                      << product.getStock() << ").\n";
            return;
        }

        // 如果数量合理，继续正常加入购物车
        Customer* customer = dynamic_cast<Customer*>(users[username]);
        if (customer) {
            customer->getCart().addItem(product, quantity);
        }
        saveCartToFile(currentUsername);

        return;
    }
}

                    
                }
            }
            std::cout << "未在系统中找到该商品.\n";
        } else {
            std::cout << "只有顾客有购物车.\n";
        }
    } else {
        std::cout << "未找到该用户.\n";
    }
}

void System::removeFromCart(const std::string& username, const std::string& productName) {
    if (currentUsername.empty()) {
    std::cout << "请登陆后操作购物车!\n";
    return;
}
if (currentUsername != username) {
    std::cout << "你只能操作你自己的购物车!\n";
    return;
}

	if (users.find(username) != users.end()) {
        Customer* customer = dynamic_cast<Customer*>(users[username]);
        if (customer) {
            customer->getCart().removeItem(productName);
            saveCartToFile(currentUsername);

        } else {
            std::cout << "只有顾客有购物车.\n";
        }
    } else {
        std::cout << "未找到该用户.\n";
    }
}

void System::displayCart(const std::string& username) const {

    if (currentUsername.empty()) {
        std::cout << "请登陆后操作购物车!\n";
        return;
    }

    if (currentUsername != username) {
        std::cout << "你只能操作你自己的购物车!\n";
        return;
    }

    auto it = users.find(username);

    if (it != users.end()) {

        Customer* customer = dynamic_cast<Customer*>(it->second);

        if (customer) {

            customer->getCart().displayCart(promoMgr);
        }
    }
}

void System::createOrder(const std::string& username, const std::string& address) {
    if (currentUsername.empty()) {
        std::cout << "请先登录!\n";
        return;
    }
    if (currentUsername != username) {
        std::cout << "你只能为自己创建订单!\n";
        return;
    }
    auto it = users.find(username);
    if (it != users.end()) {
        Customer* customer = dynamic_cast<Customer*>(it->second);
        if (customer) {
            ShoppingCart& cart = customer->getCart();
            if (cart.isEmpty()) {
                std::cout << "您的购物车是空的!\n";
                return;
            }
            // 检查库存
            for (const auto& item : cart.getItems()) {
                bool found = false;
                for (auto& product : products) {
                    if (product.getName() == item.getProduct().getName()) {
                        found = true;
                        if (item.getQuantity() > product.getStock()) {
                            std::cout << "库存不足: " << product.getName() << std::endl;
                            return;
                        }
                    }
                }
                if (!found) {
                    std::cout << "商品 " << item.getProduct().getName() << " 不存在!\n";
                    return;
                }
            }
            // 扣除库存
            for (const auto& item : cart.getItems()) {
                for (auto& product : products) {
                    if (product.getName() == item.getProduct().getName()) {
                        product.setStock(product.getStock() - item.getQuantity());
                    }
                }
            }
            // 创建订单
            std::string orderId = "ORD" + std::to_string(std::time(nullptr));
            std::vector<OrderItem> orderItems;
            for (const auto& item : cart.getItems()) {
                orderItems.emplace_back(item.getProduct(), item.getQuantity());
            }
            Order newOrder(orderId, orderItems, address, promoMgr);

            customer->getOrders().push_back(newOrder);
            saveOrdersToFile(username, promoMgr);
            cart.clearCart();
            saveCartToFile(username);  // 清空后立即写入空文件
            saveProductsToFile("C:/Users/11452/Desktop/OOP-ECommerce-System/data/products.txt");  // 同步库存变化到文件


            std::cout << "订单已经成功创建! 订单号: " << orderId << std::endl;
            
        }
    }
}

//浏览订单 （顾客） 
void System::displayOrders(const std::string& username) const {
    if (currentUsername.empty()) {
        std::cout << "请先登录！\n";
        return;
    }
    if (currentUsername != username) {
        std::cout << "你只能浏览你自己的订单!\n";
        return;
    }
    auto it = users.find(username);
    if (it != users.end()) {
        Customer* customer = dynamic_cast<Customer*>(it->second);
        if (customer) {
            const auto& orders = customer->getOrders();
            if (orders.empty()) {
                std::cout << "未找到订单.\n";
                return;
            }
            for (const auto& order : orders) {
                order.displayOrder(promoMgr);
            }
        }
    }
}

//修改订单（顾客） 
void System::modifyOrder(const std::string& username, const std::string& orderId, const std::string& newAddress, bool cancelOrder) {
    if (currentUsername.empty()) {
        std::cout << "请先登录!\n";
        return;
    }
    if (currentUsername != username) {
        std::cout << "你只能修改自己的订单!\n";
        return;
    }
    auto it = users.find(username);
    if (it != users.end()) {
        Customer* customer = dynamic_cast<Customer*>(it->second);
        if (customer) {
            for (auto& order : customer->getOrders()) {
                if (order.getOrderId() == orderId) {
                    if (order.getStatus() != "待发货") {
                        std::cout << "只有‘待发货’订单可以修改哦.\n";
                        return;
                    }
                    if (cancelOrder) {
                        // 取消订单，恢复库存
                        for (const auto& item : order.getItems()) {
                            for (auto& product : products) {
                                if (product.getName() == item.getProduct().getName()) {
                                    product.setStock(product.getStock() + item.getQuantity());
                                }
                            }
                        }
                        order.setStatus("已取消");
                        std::cout << "订单已成功取消.\n";
                        return;
                    } else {
                        order.setAddress(newAddress);
                        std::cout << "地址已成功更新.\n";
                        return;
                    }
                }
            }
            std::cout << "未找到订单.\n";
        }
    }
}

//删除订单（顾客) 
void System::deleteOrder(const std::string& username, const std::string& orderId) {
    if (currentUsername.empty()) {
        std::cout << "请先登录!\n";
        return;
    }
    if (currentUsername != username) {
        std::cout << "你只可以删除自己的订单!\n";
        return;
    }
    auto it = users.find(username);
    if (it != users.end()) {
        Customer* customer = dynamic_cast<Customer*>(it->second);
        if (customer) {
            auto& orders = customer->getOrders();
            auto itr = std::remove_if(orders.begin(), orders.end(), [&orderId](const Order& o) {
                return o.getOrderId() == orderId && o.getStatus() == "已签收";
            });
            if (itr != orders.end()) {
                orders.erase(itr, orders.end());
                std::cout << "订单已成功删除.\n";
            } else {
                std::cout << "只有已签收订单可以删除.\n";
            }
        }
    }
}

//修改订单状态（管理员） 
void System::modifyOrderStatus(const std::string& orderId, const std::string& newStatus) {
    if (!isAdminLoggedIn()) {
        std::cout << "修改失败! 只有管理员可以修改订单状态.\n";
        return;
    }

    // 检查当前用户是否为管理员
    if (currentAdmin == nullptr) {
        std::cout << "请先以管理员身份登录!\n";
        return;
    }

    // 查找所有订单
    bool found = false;
    for (auto& userPair : users) {
        Customer* customer = dynamic_cast<Customer*>(userPair.second);
        if (customer) {
            for (auto& order : customer->getOrders()) {
                if (order.getOrderId() == orderId) {
                    // 找到订单，修改状态
                    order.setStatus(newStatus);
                    std::cout << "订单状态已成功更新到 : " << newStatus << "\n";
                    found = true;
                    saveOrdersToFile(userPair.first, promoMgr);  // ? 立即保存修改后的订单

                    break;
                }
            }
        }
        if (found) break;
    }

    if (!found) {
        std::cout << "未找到订单.\n";
    }
}


void System::createPromotion() {

    if (!isAdminLoggedIn()) {
        std::cout << "拒绝访问！只有管理员可以添加促销活动。\n";
        return;
    }

    int choice;

    std::cout << "请选择促销类型:\n";
    std::cout << "1. 商品折扣\n";
    std::cout << "2. 订单满减\n";

    std::cin >> choice;

    std::time_t now = std::time(nullptr);

    int days;

    std::cout << "请输入活动持续天数: ";
    std::cin >> days;

    std::time_t end = now + days * 24 * 60 * 60;

    if (choice == 1) {

        std::string productName;
        double discountRate;

        std::cout << "请输入商品名称: ";
        std::cin >> productName;

        std::cout << "请输入折扣: ";
        std::cin >> discountRate;

        promoMgr.addProductPromotion(
            ProductDiscountPromotion(productName, discountRate, now, end)
        );

        std::cout << "商品折扣活动已添加。\n";
    }
    else if (choice == 2) {

        double threshold, discount;

        std::cout << "请输入满减门槛: ";
        std::cin >> threshold;

        std::cout << "请输入减免金额: ";
        std::cin >> discount;

        promoMgr.addOrderPromotion(
            OrderFullReductionPromotion(threshold, discount, now, end)
        );

        std::cout << "订单满减活动已添加。\n";
    }
}

void System::saveUsersToFile(const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "无法打开用户文件进行写入！\n";
        return;
    }

    for (const auto& pair : users) {
        const User* user = pair.second;
        const Customer* customer = dynamic_cast<const Customer*>(user);
        if (customer) {
            out << "C," << customer->getUsername() << "," << customer->getPassword() << "\n";
        } else if (user == admin) {
            out << "A," << user->getUsername() << "," << user->getPassword() << "\n";
        }
    }

    out.close();
}


void System::loadUsersFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        std::cerr << "无法打开用户文件进行读取！\n";
        return;
    }

    std::string line;
    while (std::getline(in, line)) {
        std::istringstream iss(line);
        std::string type, uname, pwd;
        std::getline(iss, type, ',');
        std::getline(iss, uname, ',');
        std::getline(iss, pwd, ',');

        if (type == "C") {
            users[uname] = new Customer(uname, pwd, "", "");
        } else if (type == "A") {
            admin = new Admin(uname, pwd);
            users[uname] = admin;
        }
    }

    in.close();
}

void System::loadProductsFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        std::cerr << "无法打开商品文件进行读取！\n";
        return;
    }

    std::string line;
    while (std::getline(in, line)) {
        std::istringstream iss(line);
        std::string category, name, description, priceStr, stockStr;
        std::getline(iss, category, ',');
        std::getline(iss, name, ',');
        std::getline(iss, priceStr, ',');
        std::getline(iss, description, ',');
        std::getline(iss, stockStr);

        double price = std::stod(priceStr);
        int stock = std::stoi(stockStr);

        products.emplace_back(category, name, price, description, stock);
    }

    in.close();
}

void System::saveProductsToFile(const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "无法打开商品文件进行写入！\n";
        return;
    }

    for (const auto& product : products) {
        out << product.getCategory() << ","
            << product.getName() << ","
            << product.getPrice() << ","
            << product.getDescription() << ","
            << product.getStock() << "\n";
    }

    out.close();
}


void System::saveCartToFile(const std::string& username) {
    std::ofstream out("C:/Users/11452/Desktop/OOP-ECommerce-System/data/cart_" + username + ".txt");
    if (!out) {
        std::cerr << "无法打开购物车文件写入！\n";
        return;
    }

    Customer* customer = dynamic_cast<Customer*>(users[username]);
    if (!customer) return;

    for (const auto& item : customer->getCart().getItems()) {
        out << item.getProduct().getName() << "," << item.getQuantity() << "\n";
    }

    out.close();
}



void System::loadCartFromFile(const std::string& username) {
    std::ifstream in("C:/Users/11452/Desktop/OOP-ECommerce-System/data/cart_" + username + ".txt");
    if (!in) return;

    Customer* customer = dynamic_cast<Customer*>(users[username]);
    if (!customer) return;

    ShoppingCart& cart = customer->getCart();
    cart.clearCart();

    std::string line;
    while (std::getline(in, line)) {
        std::istringstream iss(line);
        std::string productName;
        int quantity;

        std::getline(iss, productName, ',');
        iss >> quantity;

        for (const auto& product : products) {
            if (product.getName() == productName) {
                cart.addItem(product, quantity);
                break;
            }
        }
    }

    in.close();
}

void System::saveOrdersToFile(const std::string& username, const PromotionManager& promoMgr) const {
    std::string filename = "C:/Users/11452/Desktop/OOP-ECommerce-System/data/orders_" + username + ".txt";
    std::ofstream out(filename, std::ios::out);
    if (!out) {
        std::cerr << "无法打开订单文件进行写入！\n";
        return;
    }

    auto it = users.find(username);
    if (it != users.end()) {
        Customer* customer = dynamic_cast<Customer*>(it->second);
        if (customer) {
            for (const Order& order : customer->getOrders()) {
                out << order.getOrderId() << ","
                    << order.getStatus() << ","
                    << order.getAddress() << ","
                    << order.getTotalAmount() << ",";
                    std::time_t t = order.getCreateTime();
					out << std::ctime(&t);


                for (const OrderItem& item : order.getItems()) {
                    out << item.getProduct().getName() << ","
                        << item.getQuantity() << ","
                        << item.getSubtotal(promoMgr) << "\n";
                }

                out << "---\n"; // 用于分隔每个订单
            }
        }
    }

    out.close();
}

void System::loadOrdersFromFile(const std::string& username, const PromotionManager& promoMgr) {
    std::ifstream in("C:/Users/11452/Desktop/OOP-ECommerce-System/data/orders_" + username + ".txt");
    if (!in) {
        std::cerr << "无法打开订单文件进行读取!\n";
        return;
    }

    Customer* customer = dynamic_cast<Customer*>(users[username]);
    if (!customer) return;

    std::string line;
    while (std::getline(in, line)) {
        // 读取订单基本信息
        std::istringstream iss(line);
        std::string orderId, status, address;
        double totalAmount;
        std::getline(iss, orderId, ',');
        std::getline(iss, status, ',');
        std::getline(iss, address, ',');
        iss >> totalAmount;

        std::getline(in, line); // 获取时间字符串
        std::time_t createTime;
std::istringstream timeStream(line);
timeStream >> createTime;


        std::vector<OrderItem> items;

        // 读取订单项
        while (std::getline(in, line) && !line.empty() && line != "---") {
            std::istringstream itemStream(line);
            std::string name;
            int qty;
            double subtotal;
            std::getline(itemStream, name, ',');
            itemStream >> qty;
            itemStream >> subtotal;

            Product* found = nullptr;
            for (auto& p : products) {
                if (p.getName() == name) {
                    found = &p;
                    break;
                }
            }
            if (found)
                items.emplace_back(*found, qty);
        }

        // 构造订单对象
        Order order(orderId, items, address, promoMgr);
        order.setCreateTime(createTime);
        order.setStatus(status);
        customer->getOrders().push_back(order);
    }

    in.close();
}