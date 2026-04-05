#pragma once
#include <Siv3D.hpp>

namespace ODS::EX04
{
	template<class T>
	class SkipListList
	{
	protected:
		struct Node
		{
			T m_value;
			int m_height; // このノードが管理する高さ
			Array<int> m_length; // 記録しておく長さのリスト
			Array<std::shared_ptr<Node>> m_next; // ノードが持つ次のノード(高さによって複数持つ)
		};

	public:
		SkipListList()
			: m_size(0)
			, m_height(0)
			, m_null((T)NULL)
		{
			m_sentinel = NewNode(m_null, sizeof(int) * 8);
		}

		~SkipListList()
		{
			Clear();
			m_sentinel.reset();
		}

		int Size() const { return m_size; }

		// 取得
		T Get(int i)
		{
			return FindPredNode(i)->m_next[0]->m_value;
		}

		// 設定
		T Set(int i, T x)
		{
			auto u = FindPredNode(i)->m_next[0];
			T y = u->m_value;
			u->m_value = x;
			return y;
		}

		void Add(int i, T x)
		{
			auto w = NewNode(x, PickHeight());

			// 高さは高い方で更新しておく
			m_height = Max(w->m_height, m_height);

			// 追加
			Add(i, w);
		}

		T Remove(int index)
		{
			T x = m_null;
			auto u = m_sentinel;
			std::shared_ptr<Node> deleteNode;

			int currentHeight = m_height;
			int currentIndex = -1; // リスト0における現在のノードのインデックス

			while (currentHeight >= 0)
			{
				// ノードがある + まだ目標のIndexより小さい -> まだ先に進める
				while (u->m_next[currentHeight] &&
					currentIndex + u->m_length[currentHeight] < index)
				{
					currentIndex += u->m_length[currentHeight];
					u = u->m_next[currentHeight]; // 先へ
				}

				// 削除するノードより手前のノードとなるため、-1しておく
				u->m_length[currentHeight]--;

				// 現在のIndexを計算した結果nextが対象ノードだった場合
				if (currentIndex + u->m_length[currentHeight] + 1 == index && u->m_next[currentHeight])
				{
					// 値を保持
					x = u->m_next[currentHeight]->m_value;

					// u_length = u->next = u->w + w->next
					// u->wが現在の値なので、w->next分を足す
					u->m_length[currentHeight] += u->m_next[currentHeight]->m_length[currentHeight];

					// 消すノードを保持しておく
					deleteNode = u->m_next[currentHeight];

					// before: u->w->next
					// after:  u->next
					u->m_next[currentHeight] = u->m_next[currentHeight]->m_next[currentHeight];

					// 現在ノードが番兵で、参照がない場合は高さを減らしておく
					if (u == m_sentinel && !u->m_next[currentHeight])
					{
						m_height--;
					}
				}

				currentHeight--;
			}

			// 削除
			deleteNode->m_length.clear();
			deleteNode->m_next.clear();
			deleteNode.reset();

			// Count Down
			m_size--;

			return x;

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
				u->m_length.clear();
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
		std::shared_ptr<Node> FindPredNode(int index)
		{
			auto u = m_sentinel;
			int currentHeight = m_height;
			int currentIndex = -1; // リスト0における現在のノードのインデックス

			while (currentHeight >= 0)
			{
				// ノードがある + まだ目標のIndexより小さい -> まだ先に進める
				while (u->m_next[currentHeight] &&
					currentIndex + u->m_length[currentHeight] < index)
				{
					currentIndex += u->m_length[currentHeight];
					u = u->m_next[currentHeight]; // 先へ
				}

				// 一段下がる,u自体は戻ったりはしないでその位置から
				// 次の位置への探索を進めていく
				currentHeight--;
			}

			// 見つかったノードを返す
			// これでない場合はそもそもIndexが範囲外
			return u;
		}

		std::shared_ptr<Node> Add(int index, std::shared_ptr<Node> w)
		{
			auto u = m_sentinel;
			int newHeight = w->m_height;
			int currentHeight = m_height;
			int currentIndex = -1; // uのインデックス

			while (currentHeight >= 0)
			{
				// ノードがある + まだ目標のIndexより小さい -> まだ先に進める
				while (u->m_next[currentHeight] &&
					currentIndex + u->m_length[currentHeight] < index)
				{
					currentIndex += u->m_length[currentHeight];
					u = u->m_next[currentHeight]; // 先へ
				}

				// 追加より手前のノードとなるため、+1しておく
				u->m_length[currentHeight]++;

				// 対象の高さの場合
				if (currentHeight <= newHeight)
				{
					// ノードの追加
					// Before: u -> next
					// After:  u -> w -> next
					w->m_next[currentHeight] = u->m_next[currentHeight];
					u->m_next[currentHeight] = w;

					// 長さの更新
					// w_length = w->next = u->next - u->w
					// ここで u->nextはm_lengthにあり、u->wはindexの差である
					w->m_length[currentHeight] = u->m_length[currentHeight] - (index - currentIndex);

					// u_length = u->w なので、単純に差のみでOK
					u->m_length[currentHeight] = index - currentIndex;
				}

				currentHeight--;
			}

			// Count Up
			m_size++;

			return u;
		}

		// ノード作成
		std::shared_ptr<Node> NewNode(T x, int height)
		{
			auto u = std::make_shared<Node>();
			u->m_value = x;
			u->m_height = height;
			u->m_length.resize(height + 1);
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
		int m_height; // 最大の高さ
		int m_size;
		T m_null; // 見つからなかった時の値
	};
}
