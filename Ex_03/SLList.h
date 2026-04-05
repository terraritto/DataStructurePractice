#pragma once
#include <memory>

namespace ODS::EX03
{
	template<class T>
	class SLList
	{
	public:
		SLList()
			: m_size(0)
		{
		}

		int Size() const { return m_size; }

		// 追加
		T Push(T x)
		{
			std::shared_ptr<Node> u = std::make_shared<Node>(x);

			// Pushは頭に繋げるため、head側からつける
			u->m_next = m_head;
			m_head = u;

			// 初回のみTailにもつけて参照できるように
			if (m_size == 0)
			{
				m_tail = u;
			}

			// Count Up
			m_size++;

			return x;
		}

		// 削除
		T Pop()
		{
			if (m_size == 0) { return T{}; }

			T x = m_head->m_value;

			// head側から削除なので、
			// headをnextに付け替えておく
			auto u = m_head;
			m_head = u->m_next;

			// 解放
			u.reset();

			// サイズが0の場合tailにも同じ値が入ってるので、
			// ここも削除しておく
			if (--m_size == 0)
			{
				m_tail.reset();
			}

			return x;
		}

		// 追加
		bool Add(T x)
		{
			std::shared_ptr<Node> u = std::make_shared<Node>(x);


			if (m_size == 0)
			{
				// 初回のみHeadにも付ける
				m_head = u;
			}
			else
			{
				// 今の最後尾の次にマーク
				m_tail->m_next = u;
			}

			// 最後尾に追加
			m_tail = u;

			// Count Up
			m_size++;

			return true;
		}

		// 削除
		T Remove()
		{
			// Popと同じ処理
			return Pop();
		}

	protected:
		class Node
		{
		public:
			Node(T value)
				: m_value(value)
				, m_next()
			{ }

		public:
			T m_value;
			std::shared_ptr<Node> m_next;
		};

	protected:
		std::shared_ptr<Node> m_head;
		std::shared_ptr<Node> m_tail;
		int m_size;
	};
}
