#pragma once
//#include <iostream>
//using namespace std;
//namespace jxj
//{
//	class string
//	{
//	public:
//		//string()
//		//	:_str(new char[1])
//		//{
//		//	_str[0] = '\0';
//		//}
//		//string( const char* str)
//		//	:_str(new char[strlen(str)+1])
//		//{
//		//	strcpy(_str, str);
//		//}
//
//		string(const char* str = "")
//			:_str(new char[strlen(str)+1])
//		{
//			strcpy(_str, str);
//		}
//		string(const string& s)
//			:_str(new char[strlen(s._str)+1])
//		{
//			strcpy(_str, s._str);
//		}
//		~string()
//		{
//			delete[] _str;
//			_str = nullptr;
//		}
//		 string& operator=(const string& s)
//		{
//			 char* tmp = new char[strlen(s._str) + 1];
//			 strcpy(tmp, s._str);
//
//		}
//		size_t size()
//		{
//			return strlen(_str);
//		}
//		char& operator[](size_t i)
//		{
//			return _str[i];
//		}
//		char* c_str()
//		{
//			return _str;
//		}
//	private:
//		char* _str;
//	};
//
//	void teststring1()
//	{
//		string s1("abcdefg");
//		string s2;
//		for (size_t i = 0; i < s1.size(); ++i)
//		{
//			s1[i] += 1;
//			cout << s1[i] << " ";
//		}
//		for (size_t i = 0; i < s2.size(); ++i)
//		{
//			cout << s2[i] << " ";
//		}
//		cout << endl;
//	}
//
//	void teststring2()
//	{
//		string s1("hello");
//		string s2(s1);
//		cout << s1.c_str() << endl;
//		cout << s2.c_str() << endl;
//		string s3(" world");
//		s2 = s3;
//		cout << s3.c_str() << endl;
//		cout << s3.c_str() << endl;
//
//	}
//}

//#include <iostream>
//using namespace std;
//namespace jxj
//{
//	class string
//	{
//	public:
//		string(const char* s="")
//			:_str(new char[strlen(s)+1])
//		{
//			strcpy(_str, s);
//		}
//		string(const string& s)
//			:_str(new char[strlen(s._str)+1])
//		{
//			strcpy(_str, s._str);
//		}
//		~string()
//		{
//			delete[] _str;
//			_str = nullptr;
//		}
//		char& operator[](size_t i)
//		{
//			return _str[i];
//		}
//		size_t size()
//		{
//			return strlen(_str);
//		}
//		string& operator=(const string& s)
//		{
//			if (this != &s)
//			{
//				char* tmp = new char[strlen(s._str) + 1];
//				strcpy(tmp, s._str);
//				delete[] _str;
//				_str = tmp;
//			}
//			return *this;
//		}
//		char* c_size()
//		{
//			return _str;
//		}
//	private:
//		char* _str;
//	};
//
//	void teststring1()
//	{
//		string s1("abcdefg");
//		string s2(s1);
//		for (size_t i = 0; i < s2.size(); ++i)
//		{
//			cout << s2[i] << " ";
//		}
//		cout << s2.c_size() << endl;
//		cout << endl;
//		for (size_t i = 0; i < s1.size(); ++i)
//		{
//			s1[i] += 1;
//			cout << s1[i] << " ";
//		}
//		cout << endl;
//	}
//}
#include <iostream>
#include <assert.h>
using namespace std;
namespace jxj
{
	class string
	{
	public:
		typedef char* iterator;
		iterator begin()
		{
			return _str;
		}
		iterator end()
		{
			return _str+_size;
		}
		string(const char* s="")
			:_str(new char[strlen(s)+1])
			,_size(strlen(s))
			,_capacity(strlen(s))
		{
			strcpy(_str, s);
		}
		//string(const string& s)
		//	:_str(new char[strlen(s._str) + 1])
		//	, _size(strlen(s._str))
		//	, _capacity(strlen(s._str))
		//{
		//	strcpy(_str, s._str);
		//}
		string(const string& s)
			:_str(nullptr)
		{
			string tmp(s._str);
			Swap(tmp);
		}
		~string()
		{
			delete[] _str;
			_str = nullptr;
			_size = _capacity = 0;
		}
		//string& operator=(const string& str)
		//{
		//	if (this != &str)
		//	{
		//		_size = str._size;
		//		_capacity = str._capacity;
		//		char* tmp = new char[_size + 1];
		//		strcpy(tmp, str._str);
		//		delete[] _str;
		//		_str = tmp;
		//	}
		//	return *this;
		//}
		string& operator=(string s)
		{
			Swap(s);
			return *this; 
		}
		void Swap(string& s)
		{
			swap(_str, s._str);
			swap(_size, s._size);
			swap(_capacity, s._capacity);
		}
		char& operator[](size_t i)
		{
			assert(i < _size);
			return _str[i];
		}
		const char& operator[](size_t i)const
		{
			assert(i < _size);
			return _str[i];
		}
		size_t size()const
		{
			return _size;
		}
		size_t capacity()const
		{
			return _capacity;
		}
		const char* c_str()
		{
			return _str;
		}
		void reserve(size_t n)
		{
			if (n > _capacity)
			{
				char* tmp = new char[n + 1];
				strcpy(tmp, _str);
				delete[] _str;
				_str = tmp;
				_capacity = n;
			}
		}
		void push_back(char ch)
		{
			if (_size == _capacity)
			{
				size_t newcapacity = _capacity == 0 ? 2 : _capacity * 2;
				reserve(newcapacity);
			}
			_str[_size] = ch;
			_size++;
			_str[_size] = '\0';
		}
		void append(const char* str)
		{
			size_t len = strlen(str);

			if (_size+len > _capacity)
			{
				reserve(_size + len);
			}
			strcpy(_str + _size, str);
			_size += len;
			_str[_size] = '\0';
		}
		string& operator+=(char ch)
		{
			push_back(ch);
			return *this;
		}
		string& operator+=(const char* str)
		{
			append(str);
			return *this;
		}
		string& insert(size_t pos, char ch)
		{
			assert(pos <= _size);
			if (_size == _capacity)
			{
				size_t newcapacity = _capacity == 0 ? 2 : _capacity * 2;
				reserve(newcapacity);
			}
			size_t end = _size;
			while (end >=(int)pos)
			{
				_str[end+1] = _str[end];
				--end;
			}
			_str[pos] = ch;
			++_size;
			return *this;
		}
		string& insert(size_t pos, const char* str)
		{
			assert(pos <= _size);
			size_t len = strlen(str);
			if (_size + len > _capacity)
			{
				size_t newcapacity = _size + len;
				reserve(newcapacity);
			}
			size_t end = _size;
			while (end >= (int)pos)
			{
				_str[end + len] = _str[end];
				--end;
			}
			strncpy(_str + pos, str,len);
			_size += len;
			return *this;
		}
		void resize(size_t n, char ch = '\0')
		{
			if (n < _size)
			{
				_str[n] = '\0';
				_size = n;
			}
			else
			{
				if (n > _capacity)
					reserve(n);
			}
			for (size_t i = _size; i < n; ++i)
			{
				_str[i] = ch;
			}
			_size = n;
			_str[_size] = '\0';
		}
		void erase(size_t pos,size_t len = std::string::npos)
		{
			if (len >= _size - pos)
			{
				_size = pos;
				_str[_size] ='\0';
			}
			else
			{
				size_t i = pos + len;
				while (i < _size)
				{
					_str[pos++] = _str[i++];
				}
				_size -= len;
			}
		}
		size_t find(char ch, size_t pos = 0)
		{
			for (size_t i = pos; i < _size; ++i)
			{
				if (_str[i] == ch)
					return i;
			}
			return std::string::npos;
		}

		size_t find(const char* str, size_t pos = 0)
		{
			char* p = strstr(_str, str);
			if (p == nullptr)
				return std::string::npos;
			return p - _str;
		}
		bool operator<(const string& s)
		{
			int ret = strcmp(_str, s._str);
			return ret < 0;
		}
		bool operator==(const string& s)
		{
			int ret = strcmp(_str,s._str);
			return ret == 0;
		}
		bool operator<=(const string& s)
		{
			return *this < s || *this == s;
		}
		bool operator>(const string& s)
		{
			return !(*this <= s);
		}
		bool operator>=(const string& s)
		{
			return *this > s || *this == s;
		}
		bool operator!=(const string& s)
		{
			return !(*this == s);
		}
	private:
		char*  _str;
		size_t _size;
		size_t _capacity;
	};
	ostream& operator<<(ostream& out,const string& s)
	{
		for (size_t i = 0; i < s.size(); ++i)
		{
			cout << s[i];
		}
		return out;
	}
	istream& operator>>(istream& in, string& s)
	{
		while (1)
		{
			char ch;
			ch=in.get();
			if (ch == ' ' || '\0')
			{
				break;
			}
			else
			{
				s += ch;
			}
		}
		return in;
	}
	void teststring1()
	{
		string s1;
		string s2("hello");
		cout << s1 << endl;
		cout << s2 << endl;
		cout << s1.c_str() << endl;
		cout << s2.c_str() << endl;

		//三种遍历方式
		//第一种，下标遍历
		for (size_t i = 0; i < s2.size(); ++i)
		{
			s2[i] += 1;
			cout << s2[i] << " ";
		}
		cout << endl;

		//第二种，迭代器
		string::iterator it = s2.begin();
		while (it != s2.end())
		{
			*it -= 1;
			cout << *it << " ";
			++it;
		}
		cout << endl;
		//第三种,范围for，是由迭代器支持的
		for (auto it : s2)
		{
			cout << it << " ";
		}
		cout << endl;
		s2 += " world";
		cout << s2.c_str() << endl;
	}

	void teststring2()
	{
		string s1("hello");
		s1.reserve(10);
		cout << s1 << endl;
		cout << s1.size() << endl;
		cout << s1.capacity() << endl<<endl;

		s1.resize(8, 'x');
		cout << s1 << endl;
		cout << s1.size() << endl;
		cout << s1.capacity() << endl<<endl;

		s1.resize(18, 'a');
		cout << s1 << endl;
		cout << s1.size() << endl;
		cout << s1.capacity() << endl << endl;
	}

	void teststring3()
	{
		string s1("hello world");
		cout << s1 << endl;
		s1.erase(5, 2);
		cout << s1 << endl;
		s1.erase(5, 8);
		cout << s1 << endl;
	}

	void teststring4()
	{
		string s1("abcdefghi");
		cout << s1.find('d') << endl;
		cout << s1.find("efghg") << endl;
	}

	void teststring5()
	{
		string s1("abcdef");
		string s2(s1);
		cout << s1 << endl;
		cout << s2 << endl;
	}
}