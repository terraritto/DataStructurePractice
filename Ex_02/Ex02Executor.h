#pragma once
#include "../Base/ExecutorBase.h"

namespace ODS::EX02
{
	class Ex02Executor : public ExecutorBase
	{
	public:
		virtual void Initialize() override;

	private:
		void Ex02_ArrayTest();
		void Ex02_ArrayStackTest();
		void Ex02_FastArrayStackTest();
		void Ex02_ArrayQueueTest();
		void Ex02_ArrayDequeTest();
		void Ex02_DualArrayDequeTest();
		void Ex02_RootishArrayStackTest();
	};
}
