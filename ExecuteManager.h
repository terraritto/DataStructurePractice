#pragma once
#include "Ex_02/Ex02Executor.h"

class ExecuteManager
{
public:
	ExecuteManager();
	void Update();

protected:
	void Initialize();

protected:
	Array<std::shared_ptr<ExecutorBase>> m_executors;

	int m_executorIndex = 0;
	int m_funcIndex = 0;
};
