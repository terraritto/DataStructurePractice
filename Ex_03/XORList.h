#pragma once
#include <Siv3D.hpp>

namespace ODS::EX03
{
	// Linked-Listだが、Head/Tailで突っ込む想定で組む
	// Index挿入は組んでない
	template<class T>
	class XORList
	{
	protected:
		struct Node
		{
			T m_value;
			Node* m_both;
		};

	public:
		XORList()
			: m_head(nullptr)
			, m_tail(nullptr)
			, m_size(0)
		{
		}

		~XORList()
		{
			while (m_head)
			{
				// 頭から全部削除していく
				PopFront();
				Print();
			}
		}

		int Size() const { return m_size; }

		void PushFront(T value)
		{
			// node -> prevHead の形式になるように設定
			Node* node = new Node();
			node->m_value = value;
			// nullptrとxorしてもheadの値になるだけなので、そのまま突っ込む
			// ex: 110(head) ^ 000(nullptr) = 110 みたいなもの
			node->m_both = m_head;

			if (m_head != nullptr)
			{
				// headのPrevをnodeに置き換えて計算
				Node* headPrev = node;
				Node* headNext = XorOperate(m_head->m_both, nullptr);

				// bothを更新
				m_head->m_both = XorOperate(headPrev, headNext);
			}
			else
			{
				// nullptr <=> node <=> nullptrの構造にしておく
				m_tail = node;
			}

			// headを更新
			m_head = node;

			// Count Up
			m_size++;
		}

		void PushBack(T value)
		{
			// node -> prevHead の形式になるように設定
			Node* node = new Node();
			node->m_value = value;
			// nullptrとxorしてもtailの値になるだけなので、そのまま突っ込む
			// ex: 110(tail) ^ 000(nullptr) = 110 みたいなもの
			node->m_both = m_tail;

			if (m_tail != nullptr)
			{
				// tailのNextをnodeに置き換えて計算
				Node* tailPrev = XorOperate(m_tail->m_both, nullptr);
				Node* tailNext = node;

				// bothを更新
				m_tail->m_both = XorOperate(tailPrev, tailNext);
			}
			else
			{
				// nullptr <=> node <=> nullptrの構造にしておく
				m_head = node;
			}

			// tailを更新
			m_tail = node;

			// Count Up
			m_size++;
		}

		void PopFront()
		{
			// データがないならReturn
			if (m_head == nullptr)
			{
				return;
			}

			Node* current = m_head;
			Node* next = current->m_both; // headなので、bothはnextのポインタと同じはず

			if (next)
			{
				// currentはnextから見たらprevなので、XORすると更にnextが手に入る
				// current <=> next <=> nextNext の場合、nextNextのpointerを手に入れて、
				// nullptr <=> next <=> nextNextにしてる
				Node* nextNext = XorOperate(current, next->m_both);
				next->m_both = nextNext;
			}
			else
			{
				// nullptr <=> nullptrの構造にしておく
				m_tail = nullptr;
			}

			// headを更新
			m_head = next;

			// 削除
			delete current;

			// Count Down
			m_size--;
		}

		void PopBack()
		{
			// データがないならReturn
			if (m_tail == nullptr)
			{
				return;
			}

			Node* current = m_tail;
			Node* prev = current->m_both; // headなので、bothはprevのポインタと同じはず

			if (prev)
			{
				// currentはprevから見たらnextなので、XORすると更にprevが手に入る
				// prevPrev <=> prev <=> current の場合、prevPrevのpointerを手に入れて、
				// prevPrev <=> prev <=> nullptrにしてる
				Node* prevPrev = XorOperate(current, prev->m_both);
				prev->m_both = prevPrev;
			}
			else
			{
				// nullptr <=> nullptrの構造にしておく
				m_head = nullptr;
			}

			// headを更新
			m_tail = prev;

			// 削除
			delete current;

			// Count Down
			m_size--;
		}

		void Print()
		{
			Node* current = m_head;
			Node* prev = nullptr;
			String prints;
			while (current)
			{
				prints += Format(current->m_value) + U",";

				// 次へ
				Node* next = XorOperate(prev, current->m_both);
				prev = current;
				current = next;
			}

			s3d::Print << prints;
			s3d::Print << U"Size: " << Size();
		}

	protected:
		// XOR演算
		Node* XorOperate(Node* lhs, Node* rhs)
		{
			return reinterpret_cast<Node*>(reinterpret_cast<std::intptr_t>(lhs) ^ reinterpret_cast<std::intptr_t>(rhs));
		}

	protected:
		Node* m_head;
		Node* m_tail;
		int m_size;
	};
}
