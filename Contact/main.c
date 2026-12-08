#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    char num[100]; // 用于存储用户输入的字符串
    while (1) {
        printf("\n--- 通讯录管理系统 ---\n");
        printf("1. 添加联系人\n");
        printf("2. 显示所有联系人\n");
        printf("3. 删除联系人\n");
        printf("4. 修改联系人\n");
        printf("5. 查找联系人\n");
        printf("0. 退出\n");
        printf("请选择: ");
        if (fgets(num, sizeof(num), stdin) == NULL) {
            break;   // EOF 或出错
        }
        num[strcspn(num, "\n")] = '\0';      // 去换行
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
                printf("退出系统。\n");
                return 0;
            default:
                printf("输入有误，请重新输入！\n");
        }
    }
}