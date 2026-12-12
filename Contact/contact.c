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
    scanner(name, sizeof(name));
    strcpy(contacts[contact_count].name, name); // 将输入的姓名复制到联系人数组中 (strcpy用于字符串复制)
    printf("请输入电话: ");
    char phone[MAX_PHONE];
    scanner(phone, sizeof(phone));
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
        printf("  姓名: %s, 电话: %s\n", contacts[i].name, contacts[i].phone);
    }
}

void delete_contact() {
    if (contact_count == 0) {
        printf("通讯录为空，无法删除！\n");
        return;
    }

    char name[MAX_NAME];
    printf("请输入要删除的联系人姓名: ");
    scanner_to_lower(name, sizeof(name));

    int found = 0;
    int contact_find[contact_count];
    for (int i = 0; i < contact_count; i++) {
        char contact_name_lower[MAX_NAME];
        str_to_lower(contacts[i].name,  contact_name_lower);
        if ( strstr(contact_name_lower, name) != NULL ) {
            printf("姓名: %s, 电话: %s\n", contacts[i].name, contacts[i].phone);
            contact_find[found] = i;
            found++;
        }
    }

    if (found == 0) {
        printf("未找到联系人: %s\n", name);
    }else {
        printf("共找到 %d 个联系人: \n", found);
        for (int j = 0; j < found; j++) {
            printf("  第%d个: 姓名: %s, 电话: %s\n", (j+1), contacts[contact_find[j]].name, contacts[contact_find[j]].phone);
        }
        printf("请选择你要删除的联系人: \n");
        char num[100];
        int choice;
        while (1){
            scanner(num, sizeof(num));
            if (sscanf(num, "%d", &choice) != 1) {
                printf("输入有误，请重新输入！\n");
                continue;
            }
            choice--; // 用户看到的实际上是contact_find的下标+1
            if(int_is_in(choice, contact_find, (sizeof(contact_find)/sizeof(contact_find[0])))) {
                break;
            }
        }
        for (int k = contact_find[choice]; k < contact_count - 1; k++) {
            contacts[k] = contacts[k + 1]; // 将后面的联系人前移
        }
        contact_count--;
        printf("删除成功！\n");
    }
}

void modify_contact() {
    if (contact_count == 0) {
        printf("通讯录为空，无法修改！\n");
        return;
    }

    char name[MAX_NAME];
    printf("请输入要修改的联系人姓名: ");
    scanner_to_lower(name, sizeof(name));

    int found = 0;
    int contact_find[contact_count];
    for (int i = 0; i < contact_count; i++) {
        char contact_name_lower[MAX_NAME];
        str_to_lower(contacts[i].name,  contact_name_lower);
        if ( strstr(contact_name_lower, name) != NULL ) {
            printf("姓名: %s, 电话: %s\n", contacts[i].name, contacts[i].phone);
            contact_find[found] = i;
            found++;
        }
    }

    if (found == 0) {
        printf("未找到联系人: %s\n", name);
    }else {
        printf("共找到 %d 个联系人: \n", found);
        for (int j = 0; j < found; j++) {
            printf("  第%d个: 姓名: %s, 电话: %s\n", (j+1), contacts[contact_find[j]].name, contacts[contact_find[j]].phone);
        }
        printf("请选择你要修改的联系人: \n");
        char num[100];
        int choice;
        while (1){
            scanner(num, sizeof(num));
            if (sscanf(num, "%d", &choice) != 1) {
                printf("输入有误，请重新输入！\n");
                continue;
            }
            choice--; // 用户看到的实际上是contact_find的下标+1
            if((int_is_in(choice, contact_find, (sizeof(contact_find)/sizeof(contact_find[0])))) == 1) {
                break;
            }else {
                printf("输入有误，请重新输入！\n");
            }
        }
        printf("请输入新的电话: ");
        char new_phone[MAX_PHONE];
        scanner(new_phone, sizeof(new_phone));
        strcpy(contacts[contact_find[choice]].phone, new_phone);
        printf("修改成功！\n");
    }
}

void search_contact() {
    if (contact_count == 0) {
        printf("通讯录为空，无法查找！\n");
        return;
    }

    char name_or_phone[(MAX_NAME + MAX_PHONE)];
    printf("请输入要查找的联系人的姓名或电话: （支持模糊搜索）");
    scanner_to_lower(name_or_phone, sizeof(name_or_phone));

    int found = 0;
    for (int i = 0; i < contact_count; i++) {
        char contact_name_lower[MAX_NAME];
        char contact_phone_lower[MAX_PHONE];
        str_to_lower(contacts[i].name,  contact_name_lower);
        str_to_lower(contacts[i].phone, contact_phone_lower);
        if ( (strstr(contact_name_lower, name_or_phone) != NULL) || (strstr(contact_phone_lower, name_or_phone) != NULL) ) {
            printf("姓名: %s, 电话: %s\n", contacts[i].name, contacts[i].phone);
            found++;
        }
    }

    if (found == 0) {
        printf("未找到联系人: %s\n", name_or_phone);
    }else {
        printf("共找到 %d 个联系人。\n", found);
    }
}

void str_to_lower(const char* src, char* dst) {
    // src: 需要转成小写写入dst的字符串
    // dst: 被修改的字符串
    strcpy(dst, src);
    for( int i = 0 ; dst[i] ; i++ ) {
        if( dst[i] >= 'A' && dst[i] <= 'Z' ) {
            dst[i] += 32; // 将大写字母转换为小写字母
        }
    }
}

void scanner_to_lower(char* res, int size) {
    // 将输入转为小写写入res
    char buf[size];
    scanner(buf, size);
    str_to_lower(buf, res);
}

void scanner(char* res, int size) {
    // res: 得到输入结果的变量
    // size: sizeof(res)
    if (fgets(res, size, stdin) == NULL) return;
    res[strcspn(res, "\n")] = '\0';   // 去掉换行 (strcspn 用于查找字符串中首次出现指定字符的位置)
}

int int_is_in(int num, int* arr, int size) {
    // num: 需要判断是否在arr中的元素
    // arr: 数组
    // size: arr中的元素个数( sizeof(arr) / sizeof(arr[0]) )
    int valid = 0;
    for (int i = 0; i < size; i++){
        if (num == arr[i]){
            valid = 1;
            break;
        }
    }
    if (valid == 1){
        return 1;
    }else return 0;
}

void save_contacts() {
    // 保存数据（把整个数组一次性写进去）
    FILE *fp = fopen("contacts.dat", "wb"); // wb 代表 write binary
    fwrite(&contact_count, sizeof(int), 1, fp); // 先存有多少个人
    fwrite(contacts, sizeof(Contact), contact_count, fp); // 再存具体的数据
    fclose(fp);
}

int load_contacts() {
    // 读取数据
    FILE *fp = fopen("contacts.dat", "rb"); // rb 代表 read binary
    if (fp == NULL) {
        fp = fopen("contacts.dat", "ab");
        fclose(fp);
        if (fp == NULL) {
            perror("fopen");
            return 0;
        }
        fp = fopen("contacts.dat", "rb");
        if (fp == NULL) {
            perror("fopen");
            return 0;
        }
        fclose(fp);
        printf("未找到通讯录数据文件，已创建空白通讯录！\n");
        return 1;
    }
    fread(&contact_count, sizeof(int), 1, fp); // 读出来有多少个人
    fread(contacts, sizeof(Contact), contact_count, fp); // 把这几个人读进内存
    fclose(fp);
    return 1;
}