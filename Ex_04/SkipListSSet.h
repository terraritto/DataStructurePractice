#pragma once
#include <Siv3D.hpp>

namespace ODS::EX04
{
	template<class T>
	class SkipListSSet
	{
	protected:
		struct Node
		{
			T m_value;
			int m_height; // このノードが管理する高さ
			Array<std::shared_ptr<Node>> m_next; // ノードが持つ次のノード(高さによって複数持つ)
		};

	public:
		SkipListSSet()
			: m_size(0)
			, m_height(0)
			, m_null((T)NULL)
		{
			m_sentinel = NewNode(m_null, sizeof(int) * 8);
			m_stack.resize(m_sentinel->m_height);
		}

		~SkipListSSet()
		{
			Clear();
			m_sentinel.reset();
			m_stack.clear();
		}

		int Size() const { return m_size; }

		// 値の探索
		T Find(T x)
		{
			// ノードを探索
			auto u = FindPredNode(x);
			return u->m_next[0] ? u->m_next[0]->m_value : m_null; // ない場合はnullを返しとく
		}

		bool Add(T x)
		{
			auto u = m_sentinel;
			int currentHeight = m_height;

			while (currentHeight >= 0)
			{
				// ノードがある + まだ値が小さい -> まだ先に進める
				while (u->m_next[currentHeight] && u->m_next[currentHeight]->m_value < x)
				{
					u = u->m_next[currentHeight]; // 先へ
				}

				// もし同じ値が見つかったら追加は不要
				if (u->m_next[currentHeight] && u->m_next[currentHeight]->m_value == x)
				{
					return false;
				}

				// 現在の位置を記録しておく
				m_stack[currentHeight--] = u;
			}

			// ノード生成
			auto w = NewNode(x, PickHeight());

			while (m_height < w->m_height)
			{
				// 高さが足りない場合は、高さを追加
				m_stack[++m_height] = m_sentinel;
			}

			// 追加する値はスタックに記録されてる値より大きい
			// なので、stack->nextが追加ノード:wとなるように調整
			// これを高さ分辿れるように設定を行う
			for (int i = 0; i <= w->m_height; i++)
			{
				// Before: stack -> Next
				// After:  stack -> w -> Next
				w->m_next[i] = m_stack[i].lock()->m_next[i];
				m_stack[i].lock()->m_next[i] = w;
			}

			// Count Up
			m_size++;

			return true;
		}

		bool Remove(T x)
		{
			bool isRemoved = false;

			auto u = m_sentinel;
			std::shared_ptr<Node> deleteNode;
			int currentHeight = m_height;

			while (currentHeight >= 0)
			{
				// ノードがある + まだ値が小さい -> まだ先に進める
				while (u->m_next[currentHeight] && u->m_next[currentHeight]->m_value < x)
				{
					u = u->m_next[currentHeight]; // 先へ
				}

				// もし同じ値が見つかったらそれが削除するノード
				if (u->m_next[currentHeight] && u->m_next[currentHeight]->m_value == x)
				{
					isRemoved = true;
					deleteNode = u->m_next[currentHeight];

					// Before: deleteNode -> next -> nextnext
					// After:  next -> nextnext
					u->m_next[currentHeight] = u->m_next[currentHeight]->m_next[currentHeight];

					if (u == m_sentinel && !u->m_next[currentHeight])
					{
						// 番兵のnextがない=参照するデータがない
						// なので、高さを下げておく
						m_height--;
					}

				}

				currentHeight--;
			}

			if (isRemoved)
			{
				// 削除
				deleteNode.reset();
				m_size--;
			}

			return isRemoved;
		}

		void Clear()
		{
			// 一番下のノードは全てを保持している
			// なので、個々から片っ端
			auto u = m_sentinel->m_next[0];
			while (u)
			{
				// 削除
				auto n = u->m_next[0]; // 次のノードの最初の番地を保持

				// 今のノードを全削除
				u->m_next.clear();
				u.reset();

				// 次へ
				u = n;
			}

			m_sentinel->m_next.clear();
			m_sentinel->m_next.resize(sizeof(int) * 8);

			m_height = 0;
			m_size = 0;
		}

	protected:
		// ノード探索
		std::shared_ptr<Node> FindPredNode(T x)
		{
			auto u = m_sentinel;
			int currentHeight = m_height;

			while (currentHeight >= 0)
			{
				// ノードがある + まだ値が小さい -> まだ先に進める
				while (u->m_next[currentHeight] && u->m_next[currentHeight]->m_value < x)
				{
					u = u->m_next[currentHeight]; // 先へ
				}

				// 一段下がる,u自体は戻ったりはしないでその位置から
				// 次の位置への探索を進めていく
				currentHeight--;
			}

			// 見つかった値を返す
			// ない場合は見つかった中で一番近い値を返してる(ただし探してる値より大きい)
			return u;
		}

		// ノード作成
		std::shared_ptr<Node> NewNode(T x, int height)
		{
			auto u = std::make_shared<Node>();
			u->m_value = x;
			u->m_height = height;
			u->m_next.resize(height + 1);
			return u;
		}

		// 適当に高さを決定
		int PickHeight()
		{
			int32 z = RandomInt32();
			int k = 0;
			int32 m = 1;

			// ビット列の1桁目から、1が何回連続するかを数える
			while ((z & m) != 0)
			{
				// 1が続くならカウントを増やして、
				// ビット積を取るビットをずらす
				k++;
				m <<= 1;
			}

			// 連続した数を返す
			return k;
		}

	protected:
		std::shared_ptr<Node> m_sentinel; // 番兵
		Array<std::weak_ptr<Node>> m_stack; // Add時の探索時記録用
		int m_height; // 最大の高さ
		int m_size;
		T m_null; // 見つからなかった時の値
	};
}
