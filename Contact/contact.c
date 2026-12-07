#include <stdio.h>
#include <string.h>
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
    scanf("%s", contacts[contact_count].name); // C 语言字符串赋值必须用 strcpy 或者 scanf
    printf("请输入电话: ");
    scanf("%s", contacts[contact_count].phone);
    
    contact_count++;
    printf("添加成功！\n");
}