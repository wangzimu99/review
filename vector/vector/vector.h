#pragma once
#include <iostream>
#include <algorithm>
#include <assert.h>
using namespace std;
namespace jxj
{
	template <class T> 
	class vector
	{
	public:
		typedef T* iterator;
		typedef const T* const_iterator;//正确写法，const修饰的是T；
		//typedef const iterator const_iterator;错误写法，const修饰的是指针；

		iterator begin()
		{
			return _start;
		}

		const_iterator begin()const
		{
			return _start;
		}

		iterator end() 
		{
			return _finish;
		}

		const_iterator end()const
		{
			return _finish;
		}

		vector()
			:_start(nullptr)
			,_finish(nullptr)
			,_endofstorage(nullptr)	
		{ }

		//vector(const vector<T>& v)
		//{
		//	_start =new T[ v.capacity()];
		//	_finish = _start;
		//	_endofstorage = _start + v.capacity();
		//	for (size_t i = 0; i < v.size(); ++i)
		//	{
		//		*(_finish) = v[i];//需要重构[],且v为const修饰
		//		++_finish;
		//	}
		//}
		vector(const vector<T>& v)//简化方法
			:_start(nullptr)
			, _finish(nullptr)
			, _endofstorage(nullptr)
		{
			for (auto e : v)
			{
				push_back(e);
			}
		} 

		~vector()
		{
			delete[] _start;
			_start = _finish = _endofstorage = nullptr;
		}

		//赋值传统写法
		//vector<T>& operator=(const vector<T>& v)//浅拷贝问题，tmp出作用域后销毁，
		//{
		//	if (this != &v)
		//	{
		//		vector<int> tmp;
		//		tmp.reserve(v.capacity());
		//		delete[] _start;
		//		_start = tmp._start;
		//		_finish = _start + v.size();
		//		_endofstorage = _start + v.capacity();
		//	}
		//	return *this;
		//}

		vector<T>& operator=(const vector<T>& v)
		{
			if (this != &v)
			{
				iterator tmp = new T[v.capacity()];
				delete[] _start;
				_start = _finish = tmp;
				for (const T& e : v)
					*(_finish++) = e;
				_endofstorage = _start + v.capacity();
			}
			return *this;
		}
		//现代写法
		//vector<T>& operator=( vector<T> v)
		//{
		//		swap(v);
		//		return *this;
		//}

		void swap(vector<int>& v)
		{
			std::swap(_start, v._start);
			std::swap(_finish, v._finish);
			std::swap(_endofstorage, v._endofstorage);
		}

		 T& operator[](size_t i)
		{
			return _start[i];
		}

		const T& operator[](size_t i)const
		{
			return _start[i];
		}

		void push_back(T x)		
		{
			//if (_finish == _endofstorage)
			//{
			//	size_t newcapacity = capacity() == 0 ? 2 : capacity() * 2;
			//	reserve(newcapacity);
			//}
			//*_finish = x;
			//_finish++; 
			insert(_finish, x);
		}

		void pop_back()
		{
			//if(!empty())
			//--_finish;
			erase(_finish - 1);
		}

		void reserve(size_t n)
		{
			if (n > capacity())
			{
				size_t sz = size();
				T* tmp = new T[n];
				if (_start)
				{
					for (size_t i = 0; i < sz; ++i)
					{
						tmp[i] = _start[i];
					}
					delete[] _start;
				}
				_start = tmp;
				_finish = _start + sz;
				_endofstorage = _start + n;
			}
		}

		void resize(size_t n, const T& x=T())//注意缺省值，T未知类型
		{
			if (n < size())
			{
				_finish = _start + n;
			}
			else
			{
				if (capacity() < n)
					reserve(n);
				while (_finish < _start + n)
				{
					*_finish = x;
					_finish++;
				}
			}
		}

		iterator erase(iterator pos)
		{
			assert(pos >= _start&&pos<_finish);
			iterator it = pos;
			while (it < _finish)
			{
				*(it) = *(it + 1);
				++it;
			}
			--_finish;
			return pos;
		}

		void insert(iterator pos, const T& x)
		{
			assert(pos<=_finish);
			if (_finish == _endofstorage)
			{
				size_t n = pos - _start;
				size_t newcapacity = capacity() == 0 ? 2 : capacity() * 2;
				reserve(newcapacity);
				pos = _start + n;
			}
			iterator it = _finish-1;
			while (it >= pos)
			{
				*(it + 1) = *it;
				--it;
			}
			*pos = x;
			++_finish;
		}

		size_t size()const
		{
			return _finish - _start;
		}

		size_t capacity()const
		{
			return _endofstorage - _start;
		}

		bool empty()
		{
			return _finish == _start;
		}

	private:
		iterator _start;
		iterator _finish;
		iterator _endofstorage;
	};

	void printvector(const vector<int>& v)
	{
		vector<int>::const_iterator it = v.begin();
		while (it != v.end())
		{
			cout << *it << " ";
			++it;
		}
		cout << endl;
	}
	void test_vector()
	{
		vector<int> v;
		v.push_back(1);
		v.push_back(2);
		v.push_back(3);
		v.push_back(4);
		vector<int> v1(v);
		vector<int>::iterator it = v.begin();
		while (it != v.end())
		{
			cout << *it << " ";
			it++;
		}
		cout << endl;
		printvector(v1);
		vector<int> v2;
		v2 = v;
		v2.pop_back();
		v2.insert(v2.begin() + 2, 2);
		v2.insert(v2.begin() + 3, 3);
		for (size_t i = 0; i < v2.size(); ++i)
		{
			cout << v2[i] << " ";
		}
		cout << endl;
		v2.erase(v2.begin() + 2);
		for (auto& e : v2)
		{
			cout << e << " ";
		}
		cout << endl;
	}
}