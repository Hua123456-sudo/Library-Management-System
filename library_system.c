#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <locale.h>

#define USER_FILE "users.txt"
#define BOOK_FILE "books.txt"
#define BORROW_FILE "borrows.txt"

#define ID_LEN 20
#define PASS_LEN 20
#define NAME_LEN 100
#define AUTHOR_LEN 100
#define PUBLISHER_LEN 100
#define CATEGORY_LEN 50
#define DATE_LEN 30
#define USER_NAME_LEN 50

/* 用户结构体 */
typedef struct User
{
    char id[ID_LEN];
    char password[PASS_LEN];
    struct User *next;
} User;

/* 图书结构体 */
typedef struct Book
{
    char id[ID_LEN];
    char name[NAME_LEN];
    char author[AUTHOR_LEN];
    char publisher[PUBLISHER_LEN];
    char category[CATEGORY_LEN];
    int stock;
    float price;
    struct Book *next;
} Book;

/* 借阅结构体 */
typedef struct Borrow
{
    char user_id[ID_LEN];
    char user_name[USER_NAME_LEN];
    char date[DATE_LEN];
    char book_name[NAME_LEN];
    struct Borrow *next;
} Borrow;

/* 三个链表头指针 */
User *user_head = NULL;
Book *book_head = NULL;
Borrow *borrow_head = NULL;

/* 去掉字符串末尾的换行符 */
void trim_newline(char str[])
{
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n')
    {
        str[len - 1] = '\0';
    }
}

/* 输入字符串 */
void input_string(const char tip[], char str[], int size)
{
    printf("%s", tip);
    fgets(str, size, stdin);
    trim_newline(str);
}

/* 输入整数 */
int input_int(const char tip[])
{
    char line[50];
    int value;

    while (1)
    {
        printf("%s", tip);
        fgets(line, sizeof(line), stdin);
        if (sscanf(line, "%d", &value) == 1)
        {
            return value;
        }
        printf("输入有误，请重新输入。\n");
    }
}

/* 输入小数 */
float input_float(const char tip[])
{
    char line[50];
    float value;

    while (1)
    {
        printf("%s", tip);
        fgets(line, sizeof(line), stdin);
        if (sscanf(line, "%f", &value) == 1)
        {
            return value;
        }
        printf("输入有误，请重新输入。\n");
    }
}

/* 暂停 */
void press_enter()
{
    char temp[10];
    printf("\n按 Enter 键继续...");
    fgets(temp, sizeof(temp), stdin);
}

/* 打印菜单框 */
void print_menu_box(const char title[])
{
    printf("\n==================================================\n");
    printf("%s\n", title);
    printf("==================================================\n");
}

/* 创建用户节点 */
User *create_user_node(char id[], char password[])
{
    User *node = (User *)malloc(sizeof(User));
    if (node == NULL)
    {
        printf("内存申请失败！\n");
        exit(0);
    }

    strcpy(node->id, id);
    strcpy(node->password, password);
    node->next = NULL;
    return node;
}

/* 创建图书节点 */
Book *create_book_node(char id[], char name[], char author[], char publisher[], char category[], int stock, float price)
{
    Book *node = (Book *)malloc(sizeof(Book));
    if (node == NULL)
    {
        printf("内存申请失败！\n");
        exit(0);
    }

    strcpy(node->id, id);
    strcpy(node->name, name);
    strcpy(node->author, author);
    strcpy(node->publisher, publisher);
    strcpy(node->category, category);
    node->stock = stock;
    node->price = price;
    node->next = NULL;
    return node;
}

/* 创建借阅节点 */
Borrow *create_borrow_node(char user_id[], char user_name[], char date[], char book_name[])
{
    Borrow *node = (Borrow *)malloc(sizeof(Borrow));
    if (node == NULL)
    {
        printf("内存申请失败！\n");
        exit(0);
    }

    strcpy(node->user_id, user_id);
    strcpy(node->user_name, user_name);
    strcpy(node->date, date);
    strcpy(node->book_name, book_name);
    node->next = NULL;
    return node;
}

/* 用户链表尾插 */
void append_user(User *node)
{
    User *p;

    if (user_head == NULL)
    {
        user_head = node;
        return;
    }

    p = user_head;
    while (p->next != NULL)
    {
        p = p->next;
    }
    p->next = node;
}

/* 图书链表尾插 */
void append_book(Book *node)
{
    Book *p;

    if (book_head == NULL)
    {
        book_head = node;
        return;
    }

    p = book_head;
    while (p->next != NULL)
    {
        p = p->next;
    }
    p->next = node;
}

/* 借阅链表尾插 */
void append_borrow(Borrow *node)
{
    Borrow *p;

    if (borrow_head == NULL)
    {
        borrow_head = node;
        return;
    }

    p = borrow_head;
    while (p->next != NULL)
    {
        p = p->next;
    }
    p->next = node;
}

/* 按学号查找用户 */
User *find_user_by_id(char id[])
{
    User *p = user_head;

    while (p != NULL)
    {
        if (strcmp(p->id, id) == 0)
        {
            return p;
        }
        p = p->next;
    }

    return NULL;
}

/* 按书号查找图书 */
Book *find_book_by_id(char id[])
{
    Book *p = book_head;

    while (p != NULL)
    {
        if (strcmp(p->id, id) == 0)
        {
            return p;
        }
        p = p->next;
    }

    return NULL;
}

/* 按书名精确查找图书 */
Book *find_book_by_name(char name[])
{
    Book *p = book_head;

    while (p != NULL)
    {
        if (strcmp(p->name, name) == 0)
        {
            return p;
        }
        p = p->next;
    }

    return NULL;
}

/* 判断图书是否还有借阅记录 */
int is_book_borrowed(char name[])
{
    Borrow *p = borrow_head;

    while (p != NULL)
    {
        if (strcmp(p->book_name, name) == 0)
        {
            return 1;
        }
        p = p->next;
    }

    return 0;
}

/* 保存用户文件 */
void save_users()
{
    FILE *fp = fopen(USER_FILE, "w");
    User *p = user_head;

    if (fp == NULL)
    {
        printf("用户文件保存失败！\n");
        return;
    }

    while (p != NULL)
    {
        fprintf(fp, "%s %s\n", p->id, p->password);
        p = p->next;
    }

    fclose(fp);
}

/* 保存图书文件 */
void save_books()
{
    FILE *fp = fopen(BOOK_FILE, "w");
    Book *p = book_head;

    if (fp == NULL)
    {
        printf("图书文件保存失败！\n");
        return;
    }

    while (p != NULL)
    {
        fprintf(fp, "%s|%s|%s|%s|%s|%d|%.2f\n",
                p->id, p->name, p->author, p->publisher, p->category, p->stock, p->price);
        p = p->next;
    }

    fclose(fp);
}

/* 保存借阅文件 */
void save_borrows()
{
    FILE *fp = fopen(BORROW_FILE, "w");
    Borrow *p = borrow_head;

    if (fp == NULL)
    {
        printf("借阅文件保存失败！\n");
        return;
    }

    while (p != NULL)
    {
        fprintf(fp, "%s|%s|%s|%s\n", p->user_id, p->user_name, p->date, p->book_name);
        p = p->next;
    }

    fclose(fp);
}

/* 读取用户文件 */
void load_users()
{
    FILE *fp = fopen(USER_FILE, "r");
    char id[ID_LEN];
    char password[PASS_LEN];

    if (fp == NULL)
    {
        return;
    }

    while (fscanf(fp, "%19s %19s", id, password) == 2)
    {
        append_user(create_user_node(id, password));
    }

    fclose(fp);
}

/* 读取图书文件 */
void load_books()
{
    FILE *fp = fopen(BOOK_FILE, "r");
    char id[ID_LEN];
    char name[NAME_LEN];
    char author[AUTHOR_LEN];
    char publisher[PUBLISHER_LEN];
    char category[CATEGORY_LEN];
    int stock;
    float price;

    if (fp == NULL)
    {
        return;
    }

    while (fscanf(fp, "%19[^|]|%99[^|]|%99[^|]|%99[^|]|%49[^|]|%d|%f\n",
                  id, name, author, publisher, category, &stock, &price) == 7)
    {
        append_book(create_book_node(id, name, author, publisher, category, stock, price));
    }

    fclose(fp);
}

/* 读取借阅文件 */
void load_borrows()
{
    FILE *fp = fopen(BORROW_FILE, "r");
    char user_id[ID_LEN];
    char user_name[USER_NAME_LEN];
    char date[DATE_LEN];
    char book_name[NAME_LEN];

    if (fp == NULL)
    {
        return;
    }

    while (fscanf(fp, "%19[^|]|%49[^|]|%29[^|]|%99[^\n]\n", user_id, user_name, date, book_name) == 4)
    {
        append_borrow(create_borrow_node(user_id, user_name, date, book_name));
    }

    fclose(fp);
}

/* 显示一本书 */
void show_one_book(Book *p)
{
    printf("--------------------------------------------------\n");
    printf("书号: %s\n", p->id);
    printf("书名: %s\n", p->name);
    printf("作者: %s\n", p->author);
    printf("出版社: %s\n", p->publisher);
    printf("类别: %s\n", p->category);
    printf("库存: %d\n", p->stock);
    printf("单价: %.2f\n", p->price);
}

/* 显示一条借阅记录 */
void show_one_borrow(Borrow *p)
{
    printf("--------------------------------------------------\n");
    printf("证号: %s\n", p->user_id);
    printf("读者姓名: %s\n", p->user_name);
    printf("借书日期: %s\n", p->date);
    printf("书名: %s\n", p->book_name);
}

/* 创建账号 */
void create_account()
{
    char id[ID_LEN];
    char password[PASS_LEN];
    char confirm[PASS_LEN];

    print_menu_box("创建账号");
    input_string("请输入学号: ", id, sizeof(id));

    if (find_user_by_id(id) != NULL)
    {
        printf("该学号已经存在，不能重复注册。\n");
        press_enter();
        return;
    }

    input_string("请输入密码: ", password, sizeof(password));
    input_string("请再次输入密码: ", confirm, sizeof(confirm));

    if (strcmp(password, confirm) != 0)
    {
        printf("两次密码不一致，注册失败。\n");
        press_enter();
        return;
    }

    append_user(create_user_node(id, password));
    save_users();
    printf("账号创建成功！\n");
    press_enter();
}

/* 修改密码 */
void change_password()
{
    char id[ID_LEN];
    char old_password[PASS_LEN];
    char new_password[PASS_LEN];
    char confirm[PASS_LEN];
    User *user;

    print_menu_box("修改密码");
    input_string("请输入学号: ", id, sizeof(id));
    input_string("请输入原密码: ", old_password, sizeof(old_password));

    user = find_user_by_id(id);
    if (user == NULL)
    {
        printf("账号不存在。\n");
        press_enter();
        return;
    }

    if (strcmp(user->password, old_password) != 0)
    {
        printf("原密码错误。\n");
        press_enter();
        return;
    }

    input_string("请输入新密码: ", new_password, sizeof(new_password));
    input_string("请再次输入新密码: ", confirm, sizeof(confirm));

    if (strcmp(new_password, confirm) != 0)
    {
        printf("两次输入的新密码不一致。\n");
        press_enter();
        return;
    }

    strcpy(user->password, new_password);
    save_users();
    printf("密码修改成功！\n");
    press_enter();
}

/* 登录系统 */
int login_system(char current_id[])
{
    char id[ID_LEN];
    char password[PASS_LEN];
    User *user;

    print_menu_box("登录系统");
    input_string("请输入学号: ", id, sizeof(id));
    input_string("请输入密码: ", password, sizeof(password));

    user = find_user_by_id(id);
    if (user == NULL)
    {
        printf("账号不存在。\n");
        press_enter();
        return 0;
    }

    if (strcmp(user->password, password) != 0)
    {
        printf("密码错误。\n");
        press_enter();
        return 0;
    }

    strcpy(current_id, id);
    printf("登录成功！\n");
    press_enter();
    return 1;
}

/* 增加图书 */
void add_books()
{
    char id[ID_LEN];
    char name[NAME_LEN];
    char author[AUTHOR_LEN];
    char publisher[PUBLISHER_LEN];
    char category[CATEGORY_LEN];
    int stock;
    float price;
    char ch;

    print_menu_box("增加图书");

    while (1)
    {
        input_string("请输入书号: ", id, sizeof(id));
        if (find_book_by_id(id) != NULL)
        {
            printf("该书号已经存在，请重新输入。\n");
            continue;
        }

        input_string("请输入书名: ", name, sizeof(name));
        input_string("请输入作者: ", author, sizeof(author));
        input_string("请输入出版社: ", publisher, sizeof(publisher));
        input_string("请输入类别: ", category, sizeof(category));
        stock = input_int("请输入库存量: ");
        price = input_float("请输入单价: ");

        append_book(create_book_node(id, name, author, publisher, category, stock, price));
        save_books();

        printf("图书添加成功！\n");
        printf("按 Enter 键继续录入，按 Esc 键结束录入。\n");
        ch = getch();

        if (ch == 27)
        {
            break;
        }

        printf("\n");
    }

    press_enter();
}

/* 删除图书 */
void delete_book()
{
    char name[NAME_LEN];
    Book *p = book_head;
    Book *pre = NULL;
    int found = 0;

    print_menu_box("删除图书");
    input_string("请输入要删除的书名: ", name, sizeof(name));

    if (is_book_borrowed(name))
    {
        printf("该图书还有借阅记录，暂时不能删除。\n");
        press_enter();
        return;
    }

    while (p != NULL)
    {
        if (strcmp(p->name, name) == 0)
        {
            if (pre == NULL)
            {
                book_head = p->next;
            }
            else
            {
                pre->next = p->next;
            }

            free(p);
            save_books();
            printf("图书删除成功！\n");
            found = 1;
            break;
        }

        pre = p;
        p = p->next;
    }

    if (found == 0)
    {
        printf("没有找到这本书。\n");
    }

    press_enter();
}

/* 查询图书 */
void query_book()
{
    int choice;
    char key[NAME_LEN];
    Book *p = book_head;
    int found = 0;

    print_menu_box("查询图书");
    printf("1. 按书号查询\n");
    printf("2. 按书名查询\n");
    printf("3. 按作者查询\n");
    printf("4. 按类别查询\n");
    choice = input_int("请输入你的选择: ");

    input_string("请输入查询关键字: ", key, sizeof(key));

    while (p != NULL)
    {
        if (choice == 1)
        {
            if (strcmp(p->id, key) == 0)
            {
                show_one_book(p);
                found = 1;
            }
        }
        else if (choice == 2)
        {
            if (strcmp(p->name, key) == 0 || strstr(p->name, key) != NULL)
            {
                show_one_book(p);
                found = 1;
            }
        }
        else if (choice == 3)
        {
            if (strcmp(p->author, key) == 0 || strstr(p->author, key) != NULL)
            {
                show_one_book(p);
                found = 1;
            }
        }
        else if (choice == 4)
        {
            if (strcmp(p->category, key) == 0 || strstr(p->category, key) != NULL)
            {
                show_one_book(p);
                found = 1;
            }
        }

        p = p->next;
    }

    if (found == 0)
    {
        printf("没有查询到相关图书。\n");
    }

    press_enter();
}

/* 库存浏览 */
void show_all_books()
{
    Book *p = book_head;
    int count = 0;

    print_menu_box("库存浏览");

    if (p == NULL)
    {
        printf("当前没有图书信息。\n");
        press_enter();
        return;
    }

    while (p != NULL)
    {
        show_one_book(p);
        count++;
        p = p->next;
    }

    printf("--------------------------------------------------\n");
    printf("图书总数: %d\n", count);
    press_enter();
}

/* 图书管理菜单 */
void book_menu()
{
    int choice;

    while (1)
    {
        print_menu_box("图书系统");
        printf("1. 增加图书\n");
        printf("2. 删除图书\n");
        printf("3. 查询图书\n");
        printf("4. 库存浏览\n");
        printf("5. 返回上一层\n");
        choice = input_int("请输入你的选择: ");

        if (choice == 1)
        {
            add_books();
        }
        else if (choice == 2)
        {
            delete_book();
        }
        else if (choice == 3)
        {
            query_book();
        }
        else if (choice == 4)
        {
            show_all_books();
        }
        else if (choice == 5)
        {
            break;
        }
        else
        {
            printf("输入有误，请重新选择。\n");
            press_enter();
        }
    }
}

/* 借书登记 */
void borrow_book(char current_id[])
{
    char user_id[ID_LEN];
    char user_name[USER_NAME_LEN];
    char date[DATE_LEN];
    char book_name[NAME_LEN];
    Book *book;

    print_menu_box("借书登记");
    printf("当前登录账号学号: %s\n", current_id);

    input_string("请输入借书证号，直接回车可使用当前学号: ", user_id, sizeof(user_id));
    if (strlen(user_id) == 0)
    {
        strcpy(user_id, current_id);
    }

    input_string("请输入读者姓名: ", user_name, sizeof(user_name));
    input_string("请输入借书日期: ", date, sizeof(date));
    input_string("请输入书名: ", book_name, sizeof(book_name));

    book = find_book_by_name(book_name);
    if (book == NULL)
    {
        printf("没有找到这本书。\n");
        press_enter();
        return;
    }

    if (book->stock <= 0)
    {
        printf("这本书库存不足，不能借出。\n");
        press_enter();
        return;
    }

    book->stock--;
    append_borrow(create_borrow_node(user_id, user_name, date, book_name));

    save_books();
    save_borrows();

    printf("借书登记成功！\n");
    press_enter();
}

/* 还书登记 */
void return_book()
{
    char user_id[ID_LEN];
    char book_name[NAME_LEN];
    Borrow *p = borrow_head;
    Borrow *pre = NULL;
    Book *book;
    int found = 0;

    print_menu_box("还书登记");
    input_string("请输入借书证号: ", user_id, sizeof(user_id));
    input_string("请输入书名: ", book_name, sizeof(book_name));

    while (p != NULL)
    {
        if (strcmp(p->user_id, user_id) == 0 && strcmp(p->book_name, book_name) == 0)
        {
            if (pre == NULL)
            {
                borrow_head = p->next;
            }
            else
            {
                pre->next = p->next;
            }

            book = find_book_by_name(book_name);
            if (book != NULL)
            {
                book->stock++;
            }

            free(p);
            save_books();
            save_borrows();

            printf("还书登记成功！\n");
            found = 1;
            break;
        }

        pre = p;
        p = p->next;
    }

    if (found == 0)
    {
        printf("没有找到对应的借阅记录。\n");
    }

    press_enter();
}

/* 浏览所有借阅记录 */
void show_all_borrows()
{
    Borrow *p = borrow_head;
    int count = 0;

    print_menu_box("借阅情况查看");

    if (p == NULL)
    {
        printf("当前没有借阅记录。\n");
        press_enter();
        return;
    }

    while (p != NULL)
    {
        show_one_borrow(p);
        count++;
        p = p->next;
    }

    printf("--------------------------------------------------\n");
    printf("借阅记录总数: %d\n", count);
    press_enter();
}

/* 查询借书 */
void query_borrow()
{
    int choice;
    char key[NAME_LEN];
    Borrow *p = borrow_head;
    int found = 0;

    print_menu_box("查询借书");
    printf("1. 按证号查询\n");
    printf("2. 按姓名查询\n");
    choice = input_int("请输入你的选择: ");

    input_string("请输入查询关键字: ", key, sizeof(key));

    while (p != NULL)
    {
        if (choice == 1)
        {
            if (strcmp(p->user_id, key) == 0 || strstr(p->user_id, key) != NULL)
            {
                show_one_borrow(p);
                found = 1;
            }
        }
        else if (choice == 2)
        {
            if (strcmp(p->user_name, key) == 0 || strstr(p->user_name, key) != NULL)
            {
                show_one_borrow(p);
                found = 1;
            }
        }

        p = p->next;
    }

    if (found == 0)
    {
        printf("没有查询到相关借阅记录。\n");
    }

    press_enter();
}

/* 借阅管理菜单 */
void borrow_menu(char current_id[])
{
    int choice;

    while (1)
    {
        print_menu_box("借阅系统");
        printf("1. 借书登记\n");
        printf("2. 还书登记\n");
        printf("3. 借阅情况查看\n");
        printf("4. 查询借书\n");
        printf("5. 返回上一层\n");
        choice = input_int("请输入你的选择: ");

        if (choice == 1)
        {
            borrow_book(current_id);
        }
        else if (choice == 2)
        {
            return_book();
        }
        else if (choice == 3)
        {
            show_all_borrows();
        }
        else if (choice == 4)
        {
            query_borrow();
        }
        else if (choice == 5)
        {
            break;
        }
        else
        {
            printf("输入有误，请重新选择。\n");
            press_enter();
        }
    }
}

/* 二级菜单 */
void second_menu(char current_id[])
{
    int choice;

    while (1)
    {
        print_menu_box("二级菜单");
        printf("当前登录账号: %s\n", current_id);
        printf("1. 图书系统\n");
        printf("2. 借阅系统\n");
        printf("3. 退出系统 / 返回上一层\n");
        choice = input_int("请输入你的选择: ");

        if (choice == 1)
        {
            book_menu();
        }
        else if (choice == 2)
        {
            borrow_menu(current_id);
        }
        else if (choice == 3)
        {
            break;
        }
        else
        {
            printf("输入有误，请重新选择。\n");
            press_enter();
        }
    }
}

/* 一级菜单 */
void first_menu()
{
    int choice;
    char current_id[ID_LEN] = "";

    while (1)
    {
        print_menu_box("图书馆管理及借阅管理系统");
        printf("1. 登录系统\n");
        printf("2. 创建账号\n");
        printf("3. 修改密码\n");
        printf("4. 退出系统\n");
        choice = input_int("请输入你的选择: ");

        if (choice == 1)
        {
            if (login_system(current_id) == 1)
            {
                second_menu(current_id);
            }
        }
        else if (choice == 2)
        {
            create_account();
        }
        else if (choice == 3)
        {
            change_password();
        }
        else if (choice == 4)
        {
            printf("系统已退出，再见！\n");
            break;
        }
        else
        {
            printf("输入有误，请重新选择。\n");
            press_enter();
        }
    }
}

/* 释放用户链表 */
void free_users()
{
    User *p = user_head;
    User *temp;

    while (p != NULL)
    {
        temp = p;
        p = p->next;
        free(temp);
    }
}

/* 释放图书链表 */
void free_books()
{
    Book *p = book_head;
    Book *temp;

    while (p != NULL)
    {
        temp = p;
        p = p->next;
        free(temp);
    }
}

/* 释放借阅链表 */
void free_borrows()
{
    Borrow *p = borrow_head;
    Borrow *temp;

    while (p != NULL)
    {
        temp = p;
        p = p->next;
        free(temp);
    }
}

int main()
{
    /* 设置控制台为 UTF-8，避免中文乱码 */
    system("chcp 65001 > nul");
    setlocale(LC_ALL, ".UTF-8");
    /* 蓝底白字 */
    system("color 1F");

    /* 程序开始时读取文件 */
    load_users();
    load_books();
    load_borrows();

    /* 进入一级菜单 */
    first_menu();

    /* 程序结束前释放内存 */
    free_users();
    free_books();
    free_borrows();

    return 0;
}
