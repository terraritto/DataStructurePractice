#include "ExecuteManager.h"
#include "Ex_02/Ex02Executor.h"
#include "Ex_03/Ex03Executor.h"
#include "Ex_04/Ex04Executor.h"

ExecuteManager::ExecuteManager()
	: m_executorIndex(0)
	, m_funcIndex(0)
{
	Initialize();
}

void ExecuteManager::Initialize()
{
	m_executors.push_back(std::make_shared<ODS::EX02::Ex02Executor>());
	m_executors.push_back(std::make_shared<ODS::EX03::Ex03Executor>());
	m_executors.push_back(std::make_shared<ODS::EX04::Ex04Executor>());

	for (auto& executor : m_executors)
	{
		executor->Initialize();
	}
}

void ExecuteManager::Update()
{
	// 実行リストボックス
	auto& executor = m_executors[m_executorIndex];
	auto& boxState = executor->GetBoxState();
	SimpleGUI::ListBox(boxState, Vec2{ 300,100 }, 300);

	// 実行
	if (SimpleGUI::Button(U"Execute", Vec2{ 300, 50 }))
	{
		if (boxState.selectedItemIndex)
		{
			ClearPrint();
			executor->Execute(static_cast<int>(*boxState.selectedItemIndex));
		}
	}

	if (m_executorIndex > 0 && SimpleGUI::Button(U"Prev", Vec2{ 420, 50 }))
	{
		m_executorIndex--;
	}

	if (m_executorIndex < m_executors.size() - 1 && SimpleGUI::Button(U"Next", Vec2{510, 50}))
	{
		m_executorIndex++;
	}
}
