#pragma once
#include <memory>

namespace ODS::EX03
{
	template<class T>
	class DLList
	{
	protected:
		struct Node
		{
			T m_value;
			std::shared_ptr<Node> m_prev;
			std::shared_ptr<Node> m_next;
		};

	public:
		DLList()
			: m_size(0)
		{
			m_dummy = std::make_shared<Node>();
			m_dummy->m_next = m_dummy;
			m_dummy->m_prev = m_dummy;
		}

		int Size() const { return m_size; }

		T Get(int i)
		{
			GetNode(i)->m_value;
		}

		T Set(int i, T x)
		{
			auto u = GetNode(i);
			T y = u->m_value;
			u->m_value = x;
			return y;
		}


		// 追加
		void Add(int i, T x)
		{
			AddBefore(GetNode(i), x);
		}

		// 削除
		T Remove(int i)
		{
			auto w = GetNode(i);
			T x = w->m_value;
			Remove(w);
			return x;
		}

	protected:
		// Nodeの取得
		std::shared_ptr<Node> GetNode(int i)
		{
			std::shared_ptr<Node> p;
			if (i < m_size / 2)
			{
				// 前の方が近いので、前から辿る
				p = m_dummy->m_next;
				for (int j = 0; j < i; j++)
				{
					p = p->m_next;
				}
			}
			else
			{
				// 後ろの方が近いので、後ろから辿る
				p = m_dummy;
				for (int j = m_size; i < j; j--)
				{
					p = p->m_prev;
				}
			}

			return p;
		}

		// 追加処理
		std::shared_ptr<Node> AddBefore(std::shared_ptr<Node> w, T x)
		{
			std::shared_ptr<Node> u = std::make_shared<Node>();
			u->m_value = x;

			// w->prev, u, wのような順で挿入
			u->m_prev = w->m_prev;
			u->m_next = w;

			// wの前なので、prevに登録
			u->m_next->m_prev = u;

			// w->prevの後なので、nextに登録
			u->m_prev->m_next = u;

			// Count Up
			m_size++;

			return u;
		}

		// 削除処理
		void Remove(std::shared_ptr<Node> w)
		{
			// prev, w, next　-> prev, next にする
			w->m_prev->m_next = w->m_next;
			w->m_next->m_prev = w->m_prev;
			w.reset();

			// Count Down
			m_size--;
		}

	protected:
		std::shared_ptr<Node> m_dummy;
		int m_size;
	};
}
