#pragma once
#include "../Base/ExecutorBase.h"

namespace ODS::EX04
{
	class Ex04Executor : public ExecutorBase
	{
	public:
		virtual void Initialize() override;

	private:
		void Ex04_SkipListSSetTest();
		void Ex04_SkipListListTest();
	};
}
