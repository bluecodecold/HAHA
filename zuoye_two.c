#include<stdio.h>
#include<string.h>

char prog[80], token[8];
char ch;
int syn, p, m, n, kk = 1;

// -------- 词法分析 --------
void scanner() {
    for (n = 0; n < 8; n++) token[n] = '\0';
    ch = prog[p++];
    m = 0;

    while (ch == ' ' || ch == '\n' || ch == '\t')
        ch = prog[p++];

    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_') {
        while ((ch >= 'a' && ch <= 'z') ||
               (ch >= 'A' && ch <= 'Z') ||
               (ch >= '0' && ch <= '9') ||
               ch == '_') {
            token[m++] = ch;
            ch = prog[p++];
        }
        p--;
        syn = 1;   // ID
    }
    else if (ch >= '0' && ch <= '9') {
        while (ch >= '0' && ch <= '9') {
            token[m++] = ch;
            ch = prog[p++];
        }
        p--;
        syn = 2;   // NUM
    }
    else if (ch == '{') {
        syn = 3;
        token[0] = ch;
    }
    else if (ch == '}') {
        syn = 4;
        token[0] = ch;
    }
    else if (ch == '#') {
        syn = 0;   // 结束符
        token[0] = ch;
    }
    else {
        syn = -1; // 无法识别
    }

    if (syn != 0) {
        switch (syn) {
            case -1: printf("error!\n"); break;
            default: printf("(%d, %s)\n", syn, token);
        }
    }
}

void A() {
    if (syn == 1 || syn == 2) {  
        scanner();              
    }
    else if (syn == 3) {       
        scanner();            
        A();

        if (syn == 4) {        
            scanner();  
        }
        else {
            printf("缺少 '}' !\n");
            kk = 0;
        }
    }
    else {
        printf("语法错误：此处应该是 ID、NUM 或 '{'\n");
        kk = 0;
    }
}

int main() {
    printf("请输入源程序，以 # 结束：\n");
    p = 0;

    do {
        ch = getchar();
        prog[p++] = ch;
    } while (ch != '#');

    p = 0;
    printf("\n词法分析结果：\n");
    scanner();

    A();

    if (kk && syn == 0)
        printf("语法分析成功！\n");
    else
        printf("语法分析失败！\n");

    return 0;
}

