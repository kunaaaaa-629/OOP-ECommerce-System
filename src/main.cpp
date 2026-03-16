// main 函数 
#include <iostream>
#include <limits> // 针对 std::numeric_limits
#include <windows.h>
#include "../include/System.h"

int main() {
    SetConsoleOutputCP(65001);
    System system;
    int choice;
    std::string username, password, email, phone, address;
    

    while (true) {
        // Print menu
        std::cout << "\n=== 欢迎进入购物网站系统！ ===\n";
        std::cout << "1. 顾客注册\n";
        std::cout << "2. 登录\n";
        std::cout << "3. 退出登录\n";
        std::cout << "4. 添加商品 (管理员专用)\n";
        std::cout << "5. 修改商品 (管理员专用)\n";
        std::cout << "6. 删除商品 (管理员专用)\n";
        std::cout << "7. 展示商品\n";
        std::cout << "8. 搜索商品\n";
        std::cout << "9. 添加商品到购物车\n";
        std::cout << "10. 从购物车移除商品\n"; 
        std::cout << "11. 修改购物车中商品数量\n"; 
        std::cout << "12. 展示购物车\n";
        std::cout << "13. 创建订单\n"; 
        std::cout << "14. 展示订单\n";  
        std::cout << "15. 修改订单\n";  
        std::cout << "16. 删除订单\n";  
        std::cout << "17. 修改订单状态 (管理员专用)\n"; 
        std::cout << "18. 添加促销活动 (管理员专用)\n";
        std::cout << "19. 退出系统\n";


        int choice;
while (true) {
    std::cout << "请输入你的选择: ";
    std::cin >> choice;

    if (std::cin.fail()) {
        std::cin.clear();  // 清除错误状态
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // 清空缓冲区
        std::cout << "输入非法，请输入数字编号！\n";
        continue;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // 清空回车后的残留
    break;
}


        switch (choice) {
            case 1: { // 顾客注册
                std::cout << "请输入用户名: ";
                std::cin >> username;
                std::cout << "请输入密码: ";
                std::cin >> password;
                std::cout << "请输入邮箱地址: ";
                std::cin >> email;
                std::cout << "请输入电话号码: ";
                std::cin >> phone;
                system.registerCustomer(username, password, email, phone);
                break;
            }

            case 2: { // 登录
                std::cout << "请输入用户名: ";
                std::cin >> username;
                std::cout << "请输入密码: ";
                std::cin >> password;
                if (system.login(username, password)) {
                    std::cout << "欢迎, " << username << "!\n";
                }
                break;
            }

            case 3: // 退出登录
                system.logout();
                break;

            case 4: { // 添加产品
                std::string category, name, description;
                double price;
                int stock;

                std::cout << "输入商品类别: ";
                std::cin >> category;
                std::cout << "输入商品名称: ";
                std::cin >> name;
                std::cout << "输入商品价格: ";
                while (!(std::cin >> price)) {
                    std::cout << "非法输入! 请输入合法价格: ";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
                std::cout << "输入商品描述: ";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::getline(std::cin, description);
                std::cout << "输入商品库存: ";
                while (!(std::cin >> stock)) {
                    std::cout << "非法输入! 请输入合法库存: ";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }

                system.addProduct(category, name, price, description, stock);
                break;
            }

            case 5: { // 修改商品
                std::string name;
                std::cout << "输入修改产品名称: ";
                std::cin >> name;
                system.modifyProduct(name);
                break;
            }

            case 6: { // 删除商品
                std::string name;
                std::cout << "输入删除产品名称: ";
                std::cin >> name;
                system.deleteProduct(name);
                break;
            }

            case 7: // 展示商品
                system.displayProducts();
                break;

            case 8: { // 搜索商品 
                std::string keyword;
                std::cout << "请输入你要搜索的商品: ";
                std::cin >> keyword;
                system.searchProducts(keyword);
                break;
            }

            case 9: { // 添加到购物车
                std::cout << "请输入你要添加的商品名称: ";
                std::string productName;
                int quantity;
                std::cin >> productName;
                std::cout << "请输入数量: ";
                std::cin >> quantity;
                system.addToCart(username, productName, quantity);
                break;
            }

            case 10: { // 从购物车移除商品
                std::cout << "请输入你要移除的商品名称: ";
                std::string productName;
                std::cin >> productName;
                system.removeFromCart(username, productName);
                break;
            }

            case 11: { // 修改购物车中商品数量
                std::cout << "请输入你需要修改数量的商品名称: ";
                std::string productName;
                int newQuantity;
                std::cin >> productName;
                std::cout << "请输入新的商品数量: ";
                std::cin >> newQuantity;
                system.modifyCartItemQuantity(username, productName, newQuantity);
                break;
            }

            case 12: { // 展示购物车
                system.displayCart(username);
                break;
            }

            case 13: { // 创建订单
                std::cout << "请输入你需要送达的地址: ";
                std::cin.ignore();  // 忽略前面的换行符
                std::getline(std::cin, address);
                system.createOrder(username, address);
                break;
            }

            case 14: { // 展示订单
                system.displayOrders(username);
                break;
            }

            case 15: { // 修改订单
                std::string orderId;
                std::cout << "请输入你需要修改的订单订单号: ";
                std::cin >> orderId;
                std::cout << "请输入新的送达地址: ";
                std::cin.ignore(); // 忽略前面的换行符
                std::getline(std::cin, address);
                std::cout << "是否取消订单? (y/n): ";
                char cancel;
                std::cin >> cancel;
                bool cancelOrder = (cancel == 'y' || cancel == 'Y');
                system.modifyOrder(username, orderId, address, cancelOrder);
                break;
            }

            case 16: { // 删除订单
                std::string orderId;
                std::cout << "请输入你需要删除的订单订单号: ";
                std::cin >> orderId;
                system.deleteOrder(username, orderId);
                break;
            }

            
                
            case 17: { // 修改订单状态
    			if (!system.isAdminLoggedIn()) {
     			   std::cout << "只有管理员可以修改订单状态哦.\n";
       			break;
    			}

   				 std::string orderId, newStatus;
  				 std::cout << "输入你需要修改状态的订单订单号: ";
   				 std::cin >> orderId;

   				 std::cout << "输入新的订单状态 (待发货/已发货/已签收): ";
   				 std::cin >> newStatus;

   				 // 调用系统修改订单状态的方法
   				 system.modifyOrderStatus(orderId, newStatus);
    			break;
			}

			case 18: {//添加促销活动（管理员专用） 
   			 system.createPromotion();
   			 break;
			}



			case 19: // 退出系统
                std::cout << "正在退出系统. 再见!\n";
                return 0;

				default: // 非法选择
                std::cout << "非法选择! 请重试.\n";
                break;
        }
    }

    return 0;
}

