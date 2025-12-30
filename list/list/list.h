#pragma once
#include <assert.h>
namespace jxj
{
	template <class T>
	struct __list_node//构造节点
	{
		__list_node<T>* _next;
		__list_node<T>* _prev;
		T _data;
		__list_node(const T& x = T())//支持默认构造和显式初始化，内置类型（比如int）：T()会初始化为0；自定义类型（比如string）：T()会调用T的默认构造函数（string()等价于空字符串）
			:_data(x)
			,_next(nullptr)
			,_prev(nullptr)
		{}
	};

	template <class T,class Ref, class Ptr>//目的是为了支持const_iterator,方便简洁；否则需要再构建一个模板类，template<class const T>
	struct __list_iterator
	{
		typedef __list_node<T> node;
		typedef __list_iterator<T,Ref,Ptr> self;
		node* _node;
		__list_iterator(node* n=nullptr)
			: _node(n)
		{}

		Ref operator*()
		{
			return _node->_data;
		}

		bool operator==(self it)
		{
			return _node == it._node;
		}

		bool operator!=(self it)
		{
			return !(_node == it._node);
		}

		self& operator++()
		{
			_node=_node->_next;
			return *this;
		}

		self operator++(int)
		{
			self tmp(*this);
			_node = _node->_next;
			return tmp;
		}

		self& operator--()
		{
			_node = _node->_prev;
			return *this;
		}

		self operator--(int)
		{
			self tmp(*this);
			_node = _node->_prev;
			return tmp;
		}
	};

	//双向循环链表
	template <class T>
	class list
	{
		typedef __list_node<T> node;
	public:
		typedef __list_iterator<T,T&,T*> iterator;
		typedef __list_iterator<T, const T&, const T*> const_iterator;
		iterator begin()
		{
			return iterator(_head->_next);//begin（）指向第一个有效元素，隐式实例化+构造函数调用
		}

		const_iterator begin()const

		{
			return  const_iterator(_head->_next);
		}
		iterator end()
		{
			return iterator(_head);
		}

		const_iterator end()const
		{
			return const_iterator(_head);
		}

		list()
		{
			_head = new node;
			_head->_next = _head;
			_head->_prev = _head;
		}

		list(const list& lt)
		{
			_head = new node;
			_head->_next = _head;
			_head->_prev = _head;
			for (auto& e : lt)
			{
				push_back(e);
			}
		}

		list operator=(const list& lt)//赋值运算符重构的传统写法
		{
			if (this != &lt)
			{
				clear();
				for (auto& e : lt)
				{
					push_back(e);
				}
			}
			return *this;
		}

		//list operator=(list lt)//赋值运算符重构的现代写法
		//{
		//	std::swap(_head, lt._head);
		//	return *this;
		//}

		void push_back(const T& x)
		{
			node* newnode = new node(x);
			node* tail = _head->_prev;
			newnode->_prev = tail;
			tail->_next = newnode;
			newnode->_next = _head;
			_head->_prev = newnode;
			//insert（end(),x）;
		}
		void pop_back()
		{
			node* tail = _head->_prev;
			tail->_prev->_next = _head;
			_head->_prev = tail->_prev;
			//delete tial;
		}

		void push_front(const T& x)
		{
			insert(begin(), x);
		}

		void pop_front()
		{
			earse(begin());
		}

		void insert(iterator pos, const T& x)
		{
			node* newnode = new node(x);
			node* tmp = pos._node;
			newnode->_next = tmp;
			newnode->_prev = tmp->_prev;
			tmp->_prev->_next = newnode;
			tmp->_prev = newnode;
		}

		void erase(iterator pos)
		{
			assert(pos != end());
			node* curr = pos._node;
			curr->_prev->_next = curr->_next;
			curr->_next->_prev = curr->_prev;
			delete curr;
		}

		void clear()
		{
			iterator it = begin();
			while (it != end())
			{
				erase(it++);
			}
		}

		~list()
		{
			clear();
			delete _head;
			_head = nullptr;
		}
	private:
		node* _head;
	};

	void test_list()
	{
		list<int> lt;
		lt.push_back(1);
		lt.push_back(2);
		lt.push_back(3);
		lt.push_back(4);
		lt.pop_back();
		lt.insert(lt.begin(), 0);
		list<int>::iterator it = lt.begin();
		while (it != lt.end())
		{
			std::cout << *it << " ";
			++it;
		}
		std::cout << std::endl;

		list<int> lt1(lt);
		list<int>::iterator it1 = lt1.begin();
		while (it1 != lt1.end())
		{
			std::cout << *it1 << " ";
			++it1;
		}
		std::cout << std::endl;

		list<int> lt2;
		lt2 = lt;
		lt2.push_back(4);
		lt2.push_back(5);
		list<int>::iterator it2 = lt2.begin();
		while (it2 != lt2.end())
		{
			std::cout << *it2 << " ";
			++it2;
		}
		std::cout << std::endl;
	}
}