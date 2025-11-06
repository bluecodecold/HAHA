#include<stdio.h>
#include<string.h>

char prog[80],token[8];
char ch;
int syn,p,m,n,sum,kk=1;


void scanner()
{
	for(n=0;n<8;n++)
	token[n] = '\0';
	ch = prog[p++];
	m = 0;
	
	while(ch == ' ')
		ch = prog[p++];
	if(ch >= '0'&& ch <= '9')
	{
		while(ch >= '0' && ch <= '9')
		{
			token[m++] = ch;
			ch = prog[p++];
		}
		p--;
		syn = 3;
	} 
	else if (ch == '(')
	{
		syn = 1;
		token[0] = ch;
		}	
	else if (ch == ')')
	{
		syn = 2;
		token[0] = ch;
	}
	else if (ch =='#')
	{
		syn = 0;
		token[0]=ch;
	}
	else syn = -1;
	
	if (syn!=0)
	{
		switch(syn)
		{
			case -1:printf("error!\n");
			break;
			
			default:printf("(%d,%s)\n",syn,token);
		}
	}
	return;
}


void A()
{
	if(syn==1)
	{
		scanner();
		A();
		if(syn==2)
		
			scanner();
		else
		{
			printf("此处该出现')'！\n");
			kk=0;
		}
	}
	else if(syn ==3)
		scanner();
	else
	{
		printf("此处该出现一个数字或者'('!\n");
		kk=0;
	}
}


int main()
{
	printf("\n请输入源程序，以#结束:\n");
	p = 0;
	do{
		ch = getchar();
		prog[p++] = ch;
	}while(ch!='#');
	p = 0;
	printf("\n词法分析和语法分析的结果是:\n");
	scanner();
	A();
	if(syn ==0&&kk)
		printf("语法分析成功!\n");
	else printf("语法分析不成功!\n");
	return 0;
}
