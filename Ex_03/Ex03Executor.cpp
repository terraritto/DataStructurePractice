#include "Ex03Executor.h"
#include "DLList.h"
#include "SEList.h"
#include "SLList.h"
#include "XORList.h"

namespace ODS::EX03
{
	void Ex03Executor::Initialize()
	{
		m_functions.push_back([&]() { Ex03_SLListTest(); });
		m_functions.push_back([&]() { Ex03_DLListTest(); });
		m_functions.push_back([&]() { Ex03_SEListTest(); });
		m_functions.push_back([&]() { Ex03_XorListTest(); });

		m_boxState = ListBoxState
		{
			{
				U"SLList",
				U"DLList",
				U"SEList",
				U"XORList",
			}
		};
	}

	void Ex03Executor::Ex03_SLListTest()
	{
		SLList<int> list;

		// 1
		list.Add(1);

		// 2 1
		list.Push(2);

		// 2 1 3
		list.Add(3);

		// 2 1 3 4
		list.Add(4);

		// 5 2 1 3 4
		list.Push(5);

		// 6 5 2 1 3 4
		list.Push(6);

		int count = 0;
		while (list.Size() != 0)
		{
			if (count % 2 == 0)
			{
				Print << Format(list.Pop());
			}
			else
			{
				Print << Format(list.Remove());
			}

			count++;
		}
	}

	void Ex03Executor::Ex03_DLListTest()
	{
		DLList<int> list;

		for (int i = 0; i < 10; i++)
		{
			list.Add(i%2 == 0 ? 0 : list.Size() - 1, i);
		}

		list.Set(5, 100);

		while (list.Size() != 0)
		{
			Print << Format(list.Remove(0));
		}
	}

	void Ex03Executor::Ex03_SEListTest()
	{
		SEList<int> list{4};

		for (int i = 0; i < 1000; i++)
		{
			list.Add(i % 2 == 0 ? 0 : list.Size() - 1, i);
		}

		list.Set(460, 99999);
		list.Set(500, 99999);

		for (int i = 0; i < 990; i++)
		{
			list.Remove(Random(0, list.Size() - 1));
		}

		while (list.Size() != 0)
		{
			Print << Format(list.Remove(0));
		}
	}

	void Ex03Executor::Ex03_XorListTest()
	{
		XORList<int> list;
		for (int i = 0; i < 3; i++)
		{
			list.PushBack(i);
		}

		for (int i = 10; i < 20; i += 2)
		{
			list.PushFront(i);
		}

		list.Print();
	}
}
