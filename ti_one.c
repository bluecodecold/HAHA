#include<stdio.h>
#include<string.h>

char prog[80],token[8];
char ch;
int syn,p,m,n,sum,kk=1;
void scanner() {
    for(n = 0; n < 8; n++) token[n] = '\0';
    ch = prog[p++];                         
    m = 0;

    while(ch == ' ' || ch == '\n' || ch == '\t') 
        ch = prog[p++];

    if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_') {
        
        while ((ch >= 'a' && ch <= 'z') ||
               (ch >= 'A' && ch <= 'Z') ||
               (ch >= '0' && ch <= '9') ||
               ch == '_') 
		{
            token[m++] = ch;
            ch = prog[p++];
        }
        p--;
        syn = 1; 
    }
    else if (ch >= '0' && ch <= '9') {
        
        while (ch >= '0' && ch <= '9') {
            token[m++] = ch;
            ch = prog[p++];
        }
        p--;
        syn = 2; 
    }
    else if (ch == '{') {
        syn = 3; token[0] = ch;
    }
    else if (ch == '}') {
        syn = 4; token[0] = ch;
    }
    else if (ch == '#') {
        syn = 0; token[0] = ch;
    }
    else {
        syn = -1; 
    }

    if (syn != 0) {
        switch (syn) {
            case -1: printf("error!\n"); break;
            default: printf("(%d,%s)\n", syn, token);
        }
    }
}


int main()
{
	printf("请输入源程序,以#结束:\n");
	p=0;
	do{
		ch = getchar();
		prog[p++] =ch;
	} 
	while(ch!='#');
	p = 0;
	printf("\n词法分析的结果是:\n");
	scanner();
	while(syn!=0)
	{
		scanner();
	}
	return 0;
}
