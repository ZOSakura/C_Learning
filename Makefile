# 编译器
CC = gcc
# 编译参数：开启所有警告，显示颜色
CFLAGS = -Wall -Wextra -g

# 目标：生成 contact.exe
contact.exe: Contact/main.c Contact/contact.c Contact/contact.h
	$(CC) $(CFLAGS) Contact/main.c Contact/contact.c -o contact.exe

# 清理生成的文件
clean:
	rm -f contact contact.exe *.o