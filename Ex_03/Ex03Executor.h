#pragma once
#include "../Base/ExecutorBase.h"

namespace ODS::EX03
{
	class Ex03Executor : public ExecutorBase
	{
	public:
		virtual void Initialize() override;

	private:
		void Ex03_SLListTest();
		void Ex03_DLListTest();
		void Ex03_SEListTest();
		void Ex03_XorListTest();
	};
}
