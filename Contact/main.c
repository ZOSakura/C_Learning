#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    while (1) {
        printf("\n--- 通讯录管理系统 ---\n");
        printf("1. 添加联系人\n");
        printf("2. 显示所有联系人\n");
        printf("0. 退出\n");
        printf("请选择: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_contact();
                break;
            case 2:
                // display_contacts();
                break;
            case 0:
                printf("退出系统。\n");
                return 0;
            default:
                printf("输入有误，请重新输入！\n");
        }
    }
}