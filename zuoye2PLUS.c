#include <stdio.h>

char prog[80];
char ch;       // 当前字符
char syn;      // 当前符号
int p = 0;     // 输入位置
int kk = 1;    // 语法是否正确标志

// -------- 词法分析 --------
void scanner() {
    ch = prog[p++];   // 取下一个字符

    // 跳过空格、换行、制表符
    while (ch == ' ' || ch == '\n' || ch == '\t') {
        ch = prog[p++];
    }

    // 判断终结符
    if (ch == '(' || ch == ')' || ch == 'a' || ch == 'b' || ch == 'd' || ch == 'e') {
        syn = ch;
    }
    else if (ch == '#') {  // 输入结束
        syn = '#';
    }
    else {
        syn = '?';
        printf("scanner error: 不认识的符号 '%c'\n", ch);
        kk = 0;
    }
}

// -------- 语法分析函数 --------
void B();  // 提前声明
void S();
void A();

void B() {
    if (syn == 'd') {
        scanner();
        B();  // 递归匹配 dB
    }
    else {
        // ε，直接返回
        return;
    }
}

void A() {
    if (syn == 'e') {
        scanner();
        B();
    }
    else if (syn == 'd') {
        scanner();
        S();
        B();
    }
    else {
        printf("A() 语法错误：应为 'e' 或 'd'\n");
        kk = 0;
    }
}

void S() {
    if (syn == '(') {
        scanner();
        A();
        if (syn == ')') {
            scanner();
        } else {
            printf("S() 缺少 ')'\n");
            kk = 0;
        }
    }
    else if (syn == 'a') {
        scanner();
        A();
        if (syn == 'b') {
            scanner();
        } else {
            printf("S() 缺少 'b'\n");
            kk = 0;
        }
    }
    else {
        printf("S() 语法错误：应为 '(' 或 'a'\n");
        kk = 0;
    }
}

// -------- 主函数 --------
int main() {
    printf("请输入程序，以 # 结束：\n");
    p = 0;

    char c;
    do {
        c = getchar();
        prog[p++] = c;
    } while (c != '#');

    p = 0;
    scanner();  // 初始化第一个符号

    S();        // 从起始符号 S 开始分析

    if (kk && syn == '#') {
        printf("语法分析成功！\n");
    } else {
        printf("语法分析失败！\n");
    }

    return 0;
}

