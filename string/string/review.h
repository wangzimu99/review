#pragma once
#include <iostream>
//using namespace std;
namespace wzm
{
	class string
	{
	public:
		string(const char* str = "")
			:_str(new char[strlen(str)+1])
		{
			strcpy(_str, str);
		}
		string(const string& s)
			:_str(new char[strlen(s._str)+1])
		{
			strcpy(_str, s._str);
		}
		string& operator=(const string& s)
		{
			if (this != &s)
			{
				char* tmp = new char[strlen(s._str) + 1];
				strcpy(tmp, s._str);
				delete[] _str;
				_str = tmp;
			}
			return *this;
		}
		~string()
		{
			delete[] _str;
			_str = nullptr;
		}
		char& operator[](size_t i)
		{
			return _str[i];
		}
		char* c_size()
		{
			return _str;
		}
		size_t size()
		{
			return strlen(_str);
		}
	private:
		char* _str;
	};

	void teststring1()
	{
		string s1;
		string s2("abcdefg");
		string s3(s2);
		for (size_t i = 0; i < s2.size(); ++i)
		{
			cout << s2[i] << " ";
		}
		cout << endl;
		for (size_t i = 0; i < s3.size(); ++i)
		{
			cout << s3[i] << " ";
		}
		cout << endl;
		s1 = s2;
		cout << s1.c_size() << endl;
	}
}