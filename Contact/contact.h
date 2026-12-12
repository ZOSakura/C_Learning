// 1. 头文件保护（极其重要！防止被多次 #include 导致重复定义报错）
// 头文件保护的原理：第一次 #include contact.h 时，CONTACT_H 没有定义过，所以会定义 CONTACT_H 并执行后续代码
// 也可以使用 #pragma once 来实现头文件保护，但不如这种方式通用
#ifndef CONTACT_H
#define CONTACT_H

// 2. 定义常量（类似 Java 里的 static final）
#define MAX_NAME 50
#define MAX_PHONE 20
#define MAX_CONTACTS 1000

// 3. 定义数据结构（相当于 Java 里的实体类）
typedef struct {
    char name[MAX_NAME];    // 姓名
    char phone[MAX_PHONE];  // 电话
    // 如果你以后想加年龄、地址，直接在这里加就行
} Contact;

// 4. 声明全局变量（让其他文件也能访问这个数组）
// extern 关键字意思是：“这个变量我在 contact.c 里定义了，其他文件只是引用一下”
extern Contact contacts[MAX_CONTACTS]; // 相当于 Java 里的 List<Contact>
extern int contact_count;              // 相当于 list.size()

// 5. 声明函数（相当于 Java 的 Interface 接口）
// 注意：C 语言里没有 public，默认全都是 public 的
void add_contact(void);
void delete_contact(void);
void modify_contact(void);
void search_contact(void);
void display_contacts(void);
void str_to_lower(const char* src, char* dst);
void scanner_to_lower(char* res, int size);
void scanner(char* res, int size);
int int_is_in(int num, int* arr, int size);
void save_contacts();
int load_contacts();

#endif // CONTACT_H 结束标志