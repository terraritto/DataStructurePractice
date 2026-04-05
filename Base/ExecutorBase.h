#pragma once
#include <Siv3D.hpp>

class ExecutorBase
{
public:
	void Execute(int index);
	ListBoxState& GetBoxState() { return m_boxState; }
	virtual void Initialize() = 0;

protected:
	Array<std::function<void()>> m_functions;
	ListBoxState m_boxState;
};
