#include "Ex02Executor.h"
#include "ArrayDeque.h"
#include "ArrayQueue.h"
#include "ArrayStack.h"
#include "DualArrayDeque.h"
#include "FastArrayStack.h"
#include "RootishArrayStack.h"
#include "TArray.h"

namespace ODS::EX02
{
	void Ex02Executor::Initialize()
	{
		m_functions.push_back([&]() { Ex02_ArrayTest(); });
		m_functions.push_back([&]() { Ex02_ArrayStackTest(); });
		m_functions.push_back([&]() { Ex02_FastArrayStackTest(); });
		m_functions.push_back([&]() { Ex02_ArrayQueueTest(); });
		m_functions.push_back([&]() { Ex02_ArrayDequeTest(); });
		m_functions.push_back([&]() { Ex02_DualArrayDequeTest(); });
		m_functions.push_back([&]() { Ex02_RootishArrayStackTest(); });

		m_boxState = ListBoxState
		{
			{
				U"TArray",
				U"ArrayStack",
				U"FastArrayStack",
				U"ArrayQueue",
				U"ArrayDeque",
				U"DualArrayDeque",
				U"RootishArrayStack"
			}
		};
	}

	void Ex02Executor::Ex02_ArrayTest()
	{
		TArray<int> a{ 3 };
		a[0] = 1; a[1] = 2; a[2] = 3;
		Print << U"Size: " << Format(a.m_length);
		Print << U"a[0] = " << Format(a[0]);
		Print << U"a[1] = " << Format(a[1]);
		Print << U"a[2] = " << Format(a[2]);

		TArray<int> b{ 5 };
		b[0] = 10; b[1] = 20; b[2] = 30; b[3] = 40; b[4] = 50;
		a = b;

		Print << U"a[4] = " << Format(a[4]);
	}

	void Ex02Executor::Ex02_ArrayStackTest()
	{
		ArrayStack<int> a;

		auto ListUp = [&]()
			{
				Print << U"Size: " << Format(a.Size());
				for (int i = 0; i < a.Size(); i++)
				{
					Print << U"a[" << Format(i) << U"] = " << a.Get(i);
				}
			};

		a.Add(0, 0);
		a.Add(1, 1);
		a.Add(2, 2);
		ListUp();

		a.Set(1, 10);
		ListUp();

		a.Remove(1);
		ListUp();
	}

	void Ex02Executor::Ex02_FastArrayStackTest()
	{
		ArrayStack<int> a;
		FastArrayStack<int> b;
		Stopwatch stopwatch{};

		stopwatch.start();
		for (int j = 0; j < 100000; j++)
		{
			a.Add(0, j);
		}

		for (int j = 0; j < 100000; j++)
		{
			a.Remove(0);
		}
		stopwatch.pause();

		Print << U"ArrayStack: " << stopwatch.elapsed();
		stopwatch.reset();

		stopwatch.start();
		for (int j = 0; j < 100000; j++)
		{
			b.Add(0, j);
		}

		for (int j = 0; j < 100000; j++)
		{
			b.Remove(0);
		}
		stopwatch.pause();

		Print << U"ArrayStack: " << stopwatch.elapsed();
	}

	void Ex02Executor::Ex02_ArrayQueueTest()
	{
		ArrayQueue<int> q;

		for (int i = 0; i < 5; i++)
		{
			Print << U"Push: " << Format(i);
			q.Add(i);
		}

		Print << U"Size: " << Format(q.Size());
		Print << U"--------";

		auto ListUp = [&]()
			{
				Print << U"Pop: " << Format(q.Remove());
			};

		for (int i = 0; i < 5; i++)
		{
			ListUp();
		}

		Print << U"Size: " << Format(q.Size());
	}

	void Ex02Executor::Ex02_ArrayDequeTest()
	{
		ArrayDeque<int> q;

		for (int i = 0; i < 3; i++)
		{
			q.Add(0, i);
		}

		auto ListUp = [&]()
			{
				Print << U"Size: " << Format(q.Size());
				for (int i = 0; i < q.Size(); i++)
				{
					Print << U"a[" << Format(i) << U"] = " << q.Get(i);
				}
			};

		ListUp();

		Print << U"--------";

		q.Set(2, 10);

		ListUp();

		Print << U"--------";

		q.Remove(0);

		ListUp();
	}

	void Ex02Executor::Ex02_DualArrayDequeTest()
	{
		DualArrayDeque<int> q;

		for (int i = 0; i < 3; i++)
		{
			q.Add(0, i);
		}

		auto ListUp = [&]()
			{
				Print << U"Size: " << Format(q.Size());
				for (int i = 0; i < q.Size(); i++)
				{
					Print << U"a[" << Format(i) << U"] = " << q.Get(i);
				}
			};

		ListUp();

		Print << U"--------";

		q.Set(2, 10);

		ListUp();

		Print << U"--------";

		q.Remove(0);

		ListUp();
	}
	void Ex02Executor::Ex02_RootishArrayStackTest()
	{
		RootishArrayStack<int> q;

		auto ListUp = [&]()
			{
				Print << U"Blocks:" << Format(q.GetBlock());
				Print << U"Size: " << Format(q.Size());
				for (int i = 0; i < q.Size(); i++)
				{
					Print << U"a[" << Format(i) << U"] = " << q.Get(i);
				}
			};

		ListUp();

		Print << U"--------";

		for (int i = 0; i < 3; i++)
		{
			q.Add(0, i);
		}


		ListUp();

		Print << U"--------";

		q.Set(2, 10);

		ListUp();

		Print << U"--------";

		q.Remove(0);

		ListUp();
	}
}
