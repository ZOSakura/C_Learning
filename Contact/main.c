#include <stdio.h>
#include "contact.h"
#include <windows.h> // 用于设置控制台编码为 UTF-8

// 测试用编译代码: gcc -Wall -Wextra -fdiagnostics-color=never ./Contact/main.c ./Contact/contact.c -o contact

int main() {
    SetConsoleOutputCP(CP_UTF8); // 设置控制台输出编码为 UTF-8
    SetConsoleCP(CP_UTF8);      // 设置控制台输入编码为 UTF-8
    if (load_contacts() == 1) {
        printf("已载入通讯录数据文件！\n");
    }else {
        printf("通讯录数据文件载入失败！\n请联系程序负责人处理！\n");
    }
    int choice;
    char num[100]; // 用于存储用户输入的字符串
    while (1) {
        printf("\n--- 通讯录管理系统 ---\n");
        printf("1. 添加联系人\n");
        printf("2. 显示所有联系人\n");
        printf("3. 删除联系人\n");
        printf("4. 修改联系人\n");
        printf("5. 查找联系人（支持姓名、电话查找）\n");
        printf("0. 退出\n");
        printf("请选择: ");
        scanner(num, sizeof(num));
        if (sscanf(num, "%d", &choice) != 1) {
            printf("输入有误，请重新输入！\n");
            continue;
        }
        switch (choice) {
            case 1:
                add_contact();
                break;
            case 2:
                display_contacts();
                break;
            case 3:
                delete_contact();
                break;
            case 4:
                modify_contact();
                break;
            case 5:
                search_contact();
                break;
            case 0:
                save_contacts();
                printf("已保存并退出！\n");
                return 0;
            default:
                printf("输入有误，请重新输入！\n");
        }
    }
}