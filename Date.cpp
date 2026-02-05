#include"Date.h"

bool Date::CheckDate() const
{
	if (_month < 1 || _month>12
		|| _day<1 || _day >GetMonthDay(_year, _month))
	{
		return false;
	}
	else
	{
		return true;
	}
}


Date::Date(int year, int month, int day)
{
	_year = year;
	_month = month;
	_day = day;

	if (!CheckDate())//负负得正
	{
		cout << "非法日期:";
		Print();
	}
}

// void Date::Print(const Date* const this)
//在C++中this隐化了，可以不写
//对于一些不需要变化的函数，最好加上const

void Date::Print() const
{
	//++_year;  因为加上const，函数内对于成员变量的修改直接会报错，有利于减少bug
	cout << _year << "/" << _month << "/" << _day << endl;
}

// d1 < d2  这是使用方式
bool Date::operator<(const Date& d) const
{
	if (_year < d._year)
	{
		return true;
	}
	else if (_year == d._year)
	{
		if (_month < d._month)
		{
			return true;
		}
		else if (_month == d._month)
		{
			return _day < d._day;
		}
	}

	return false;
}


//对于这种判断重载，不需要重复写，可根据已有函数进行逻辑判断
//这里的*this < d实际就是调用了bool Date::operator<(const Date& d) const
bool Date::operator<=(const Date& d) const
{
	return *this < d || *this == d;
}

bool Date::operator>(const Date& d) const
{
	return !(*this <= d);
}

bool Date::operator>=(const Date& d) const
{
	return !(*this < d);
}

bool Date::operator==(const Date& d) const
{
	return _year == d._year
		&& _month == d._month
		&& _day == d._day;
}

bool Date::operator!=(const Date& d) const
{
	return !(*this == d);
}







// d1 += 100
//本身this被改变加上&，减少传值拷贝
Date& Date::operator+=(int day)
{
	//需要判断形参为负的情况，若不考虑，_day会出现负数，无法判断
	//day若为负,转换到Date& Date::operator-=(int day)
	if (day < 0)
	{
		return *this -= (-day);
	}

	_day += day;
	while (_day > GetMonthDay(_year, _month))
	{
		_day -= GetMonthDay(_year, _month);
		++_month;
		if (_month == 13)
		{
			_year++;
			_month = 1;
		}
	}

	return *this;
}




// d1 -= 100
Date& Date::operator-=(int day)
{
	if (day < 0)
	{
		return *this += (-day);
	}

	_day -= day;
	while (_day <= 0)
	{
		--_month;
		if (_month == 0)
		{
			_month = 12;
			--_year;
		}

		_day += GetMonthDay(_year, _month);
	}

	return *this;
}

// d1 + 100
//这里直接复用+=；由于本身this不改变，所以不需要加&；
Date Date::operator+(int day) const
{
	Date tmp = *this;
	tmp += day;

	return tmp;
}


Date Date::operator-(int day) const
{
	Date tmp = *this;
	tmp -= day;

	return tmp;
}

// d1++;
// d1.operator++(0);
Date Date::operator++(int)
{
	Date tmp = *this;
	*this += 1;
	return tmp;
}

// ++d1;
// d1.operator++();
Date& Date::operator++()
{
	*this += 1;
	return *this;
}

Date Date::operator--(int)
{
	Date tmp = *this;
	*this -= 1;
	return tmp;
}

Date& Date::operator--()
{
	*this -= 1;
	return *this;
}

// d1 - d2
int Date::operator-(const Date& d) const
{
	int flag = 1;
	//假设法，默认左大于右，相减为负数
	Date max = *this;
	Date min = d;
	//通过判断，从新确定大小并令flag = -1;
	if (*this < d)
	{
		max = d;
		min = *this;
		flag = -1;
	}

	int n = 0;
	//通过循环得到天数差 n;
	while (min != max)
	{
		++min;
		++n;
	}
	//通过 flag 得到正负差值
	return n * flag;
}

// 使用方法：d<<cout;这不符合我们的习惯;
//void Date::operator<<(ostream& out)
//{
//	out << _year << "年" << _month << "月" << _day << "日" << endl;
//}

//解决方法如下:
//用ostream&对应out，现在可以cout << d;
ostream& operator<<(ostream& out, const Date& d)
{
	out << d._year << "年" << d._month << "月" << d._day << "日" << endl;
	return out;
}

//这里补充说明一下
//	in >> d._year >> d._month >> d._day;
//  in >> d._year的返回值是cin，故接着in >> d._month
//  所以我们给 d 输入 2026 2 5 不会报错。
istream& operator>>(istream& in, Date& d)
{
	while (1)
	{
		cout << "请依次输入年月日:>";
		in >> d._year >> d._month >> d._day;

		if (!d.CheckDate())
		{
			cout << "输入日期非法:";
			d.Print();
			cout << "请重新输入!!!" << endl;
		}
		else
		{
			break;
		}
	}
	return in;
}