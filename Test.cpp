#define _CRT_SECURE_NO_WARNINGS 1
#include"Date.h"
//可以自己去尝试重载的魅力了
//以下是一些使用样例
void Test1()
{
	Date d1(2026,1,27);
	Date d2 = d1 - 100;
	d1.Print();
	d2.Print();
	cout << d1;
	cout << d2;

	d1++.Print();
	d1.Print();

	(++d1).Print();
	d1.Print();
}
int main()
{

	Test1();
	return 0;
}