#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "contact.h"

// 定义全局变量
Contact contacts[MAX_CONTACTS];
int contact_count = 0;

void add_contact() {
    if (contact_count >= MAX_CONTACTS) {
        printf("通讯录已满！\n");
        return;
    }
    
    printf("请输入姓名: ");
    char name[MAX_NAME];
    if (fgets(name, sizeof(name), stdin) == NULL) return;
    name[strcspn(name, "\n")] = '\0';   // 去掉换行
    strcpy(contacts[contact_count].name, name); // 将输入的姓名复制到联系人数组中 (strcpy用于字符串复制)
    printf("请输入电话: ");
    char phone[MAX_PHONE];
    if (fgets(phone, sizeof(phone), stdin) == NULL) return;
    phone[strcspn(phone, "\n")] = '\0';   // 去掉换行
    strcpy(contacts[contact_count].phone, phone);
    
    contact_count++;
    printf("添加成功！\n");
}

void display_contacts() {
    if (contact_count == 0) {
        printf("通讯录为空！\n");
        return;
    }
    
    printf("通讯录列表:\n");
    for (int i = 0; i < contact_count; i++) {
        printf("姓名: %s, 电话: %s\n", contacts[i].name, contacts[i].phone);
    }
}

void delete_contact() {
    if (contact_count == 0) {
        printf("通讯录为空，无法删除！\n");
        return;
    }

    char name[MAX_NAME];
    printf("请输入要删除的联系人姓名: （支持模糊搜索）");
    if (fgets(name, sizeof(name), stdin) == NULL) return;
    name[strcspn(name, "\n")] = '\0';   // 去掉换行 (strcspn 用于查找字符串中首次出现指定字符的位置)
    to_lower(name); // 将输入的关键字转换为小写

    int found = 0;
    for (int i = 0; i < contact_count; i++) {
        char contact_name_lower[MAX_NAME];
        strncpy(contact_name_lower, contacts[i].name, sizeof(contact_name_lower) - 1);
        contact_name_lower[sizeof(contact_name_lower) - 1] = '\0';
        to_lower(contact_name_lower);
        if (strstr(contact_name_lower, name) != NULL) {
            // 找到联系人，删除它
            for (int j = i; j < contact_count - 1; j++) {
                contacts[j] = contacts[j + 1]; // 将后面的联系人前移
            }
            contact_count--;
            found = 1;
            printf("删除成功！\n");
            break;
        }
    }

    if (!found) {
        printf("未找到联系人: %s\n", name);
    }
}

void modify_contact() {
    if (contact_count == 0) {
        printf("通讯录为空，无法修改！\n");
        return;
    }

    char name[MAX_NAME];
    printf("请输入要修改的联系人姓名: （支持模糊搜索）");
    if (fgets(name, sizeof(name), stdin) == NULL) return;
    name[strcspn(name, "\n")] = '\0';   // 去掉换行 (strcspn 用于查找字符串中首次出现指定字符的位置)
    to_lower(name); // 将输入的关键字转换为小写

    int found = 0;
    for (int i = 0; i < contact_count; i++) {
        char contact_name_lower[MAX_NAME];
        strncpy(contact_name_lower, contacts[i].name, sizeof(contact_name_lower) - 1);
        contact_name_lower[sizeof(contact_name_lower) - 1] = '\0';
        to_lower(contact_name_lower);
        if (strstr(contact_name_lower, name) != NULL) {
            // 找到联系人，修改它
            printf("请输入新的电话: ");
            char new_phone[MAX_PHONE];
            if (fgets(new_phone, sizeof(new_phone), stdin) == NULL) return;
            new_phone[strcspn(new_phone, "\n")] = '\0';   // 去掉换行
            strcpy(contacts[i].phone, new_phone);
            found = 1;
            printf("修改成功！\n");
            break;
        }
    }

    if (!found) {
        printf("未找到联系人: %s\n", name);
    }
}

void search_contact() {
    if (contact_count == 0) {
        printf("通讯录为空，无法查找！\n");
        return;
    }

    char name[MAX_NAME];
    printf("请输入要查找的联系人姓名: （支持模糊搜索）");
    if (fgets(name, sizeof(name), stdin) == NULL) return;
    name[strcspn(name, "\n")] = '\0';   // 去掉换行 (strcspn 用于查找字符串中首次出现指定字符的位置)
    to_lower(name); // 将输入的关键字转换为小写

    int found = 0;
    for (int i = 0; i < contact_count; i++) {
        char contact_name_lower[MAX_NAME];
        strncpy(contact_name_lower, contacts[i].name, sizeof(contact_name_lower) - 1);
        contact_name_lower[sizeof(contact_name_lower) - 1] = '\0';
        to_lower(contact_name_lower);

        if (strstr(contact_name_lower, name) != NULL) {
            printf("姓名: %s, 电话: %s\n", contacts[i].name, contacts[i].phone);
            found++;
        }
    }

    if (found == 0) {
        printf("未找到联系人: %s\n", name);
    }else {
        printf("共找到 %d 个联系人。\n", found);
    }
}

void to_lower(char* str) {
    for( int i = 0 ; str[i] ; i++ ) {
        if( str[i] >= 'A' && str[i] <= 'Z' ) {
            str[i] += 32; // 将大写字母转换为小写字母
        }
    }
}