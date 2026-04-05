#include "Ex04Executor.h"
#include "SkipListList.h"
#include "SkipListSSet.h"

namespace ODS::EX04
{
	void Ex04Executor::Initialize()
	{
		m_functions.push_back([&]() { Ex04_SkipListSSetTest(); });
		m_functions.push_back([&]() { Ex04_SkipListListTest(); });

		m_boxState = ListBoxState
		{
			{
				U"SkipListSSet",
				U"SkipListList",
			}
		};
	}
	void Ex04Executor::Ex04_SkipListSSetTest()
	{
		SkipListSSet<int> list;
		for (int i = 0; i < 1000; i++)
		{
			list.Add(Random<int>(0, 1000));
		}

		list.Clear();

		for (int i = 0; i < 1000; i++)
		{
			list.Add(Random<int>(0, 1000));
		}

		for (int i = 0; i < 5; i++)
		{
			int v = Random<int>(0, 1000);
			int r = list.Find(v);
			Print << U"Find(" << Format(v) << U") => " << Format(r);
		}

		for (int i = 0; i < 5; i++)
		{
			int v = Random<int>(0, 1000);
			bool r = list.Remove(v);
			Print << U"Remove(" << Format(v) << U") : " << Format(r);
		}

		Print << U"Size: " << Format(list.Size());
	}

	void Ex04Executor::Ex04_SkipListListTest()
	{
		SkipListList<int> list;

		for (int i = 0; i < 10; i++)
		{
			list.Add(i % 2 == 0 ? 0 : list.Size() - 1, i);
		}

		list.Set(5, 100);

		while (list.Size() != 0)
		{
			Print << Format(list.Remove(0));
		}
	}
}
