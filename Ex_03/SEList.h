#pragma once
#include <memory>
#include "BDeque.h"

namespace ODS::EX03
{
	template<class T>
	class SEList
	{
	protected:
		// Block単位でデータを持たせる
		struct Node
		{
			BDeque<T> m_deque;
			std::shared_ptr<Node> m_prev;
			std::shared_ptr<Node> m_next;

			Node(int block)
				: m_deque(block)
			{}
		};

		// データ位置を示す為のクラス
		class Location
		{
		public:
			std::shared_ptr<Node> m_node;
			int m_index;

			Location() {}
			Location(std::shared_ptr<Node> node, int index)
				: m_node(node)
				, m_index(index)
			{}
		};

	public:
		SEList(int block)
			: m_size(0)
			, m_block(block)
		{
			m_dummy = std::make_shared<Node>(block);
			m_dummy->m_next = m_dummy;
			m_dummy->m_prev = m_dummy;
		}

		int Size() const { return m_size; }

		T Get(int i)
		{
			Location location;
			GetLocation(i, location);

			// nodeとdeque内のindexが計算されてるので、
			// あとはここを参照すればよい
			return location.m_node->m_deque.Get(location.m_index);
		}

		T Set(int i, T x)
		{
			Location location;
			GetLocation(i, location);

			// nodeとdeque内のindexが計算されてるので、
			// あとはここを参照すればよい
			T y = location.m_node->m_deque.Get(location.m_index);
			location.m_node->m_deque.Set(location.m_index, x);

			return y;
		}

		// 追加
		void Add(int i, T x)
		{
			// 末尾追加
			if (i == m_size)
			{
				Add(x);
				return;
			}

			// 1:探索で空きのブロックが見つかるパターン
			// 2:探索で末尾となるパターン
			// 3:頭から探索して、末尾になる,つまりすべて埋まってるパターン

			// 位置データ構築
			Location location;
			GetLocation(i, location);

			// 現在のブロックノード
			auto u = location.m_node;
			int r = 0;

			// 空きのあるノードを探索していく
			// 探索回数はblock数という制限
			while (r < m_block && u != m_dummy && u->m_deque.Size() == m_block + 1)
			{
				u = u->m_next;
				r++;
			}

			// 1は特別な処理なし、ずらすのみでOK

			// 3のパターン、block回までに到達できないので、
			// 後のことを考えてデータをflatにする
			if (r == m_block)
			{
				// flatに
				Spread(location.m_node);

				// flatにした影響で空いてるので、ずらしをしないようにマーク
				u = location.m_node;
			}

			// 2のパターン,block回の間に末尾にまで到達してるので、特にflatにはしない
			// データを追加できるようにノード確保
			if (u == m_dummy)
			{
				u = AddBefore(u);
			}

			// 1,2のパターン,3は同じノードになってるので別段この処理はしない
			// 単純にデータをシフトさせるだけ
			// データシフト後はデータを挿入したいノードが1つ空いてる状態になる
			while (u != location.m_node)
			{
				// 前のブロックから1つ消して、今のブロックに1つ移す
				// つまり、前のブロックが1つ空いた状態
				u->m_deque.Add(0, u->m_prev->m_deque.Remove(u->m_prev->m_deque.Size() - 1));

				// 前のブロックへ
				u = u->m_prev;
			}

			// 空いてるのでデータを追加すればOK
			u->m_deque.Add(location.m_index, x);

			// Count Up
			m_size++;
		}

		// 削除
		T Remove(int i)
		{
			// 1:探索でblock個あるブロックが見つかるパターン
			// 2:探索でblock個未満で末尾になるパターン(これも一応探索したものが全部block-1個)
			//	 ただし、block個ではないので、データを整地したりはしない
			// 3:探索で末尾になる,つまりblock個すべてがblock-1個のパターン

			// 位置データ構築
			Location location;
			GetLocation(i, location);

			T y = location.m_node->m_deque.Get(location.m_index);

			// 現在のブロックノード
			auto u = location.m_node;
			int r = 0;

			// block個あるノードを探索していく
			// 探索回数はblock数という制限
			while (r < m_block && u != m_dummy && u->m_deque.Size() == m_block - 1)
			{
				u = u->m_next;
				r++;
			}

			// 1,2のパターンは追加しないので、別段ブロックの調整もいらない
			// そのため、単純に削除ステップに行けばよい

			// 3のパターン、データの整地を行う
			if (r == m_block)
			{
				// flatに
				Gather(location.m_node);
			}

			// 削除
			u = location.m_node;
			u->m_deque.Remove(location.m_index);

			// 削除によりblock-1個になってるので、埋め合わせをしていく
			// 単純に配列を左にずらしていくイメージ
			while (u->m_deque.Size() < m_block - 1 && u->m_next != m_dummy)
			{
				// ずらし
				u->m_deque.Add(u->m_next->m_deque.Remove(0));

				// 次のブロックへ
				u = u->m_next;
			}

			// 末尾が空なら必要ないので、ノードを消してしまう
			if (u->m_deque.Size() == 0)
			{
				Remove(u);
			}

			// Count Down
			m_size--;

			return y;
		}

	protected:
		// NodeデータからLocationデータを構築
		void GetLocation(int i, Location& location)
		{
			if (i < m_size / 2)
			{
				// 先頭
				auto u = m_dummy->m_next;

				// ブロック単位でスキップしていく
				while (u->m_deque.Size() <= i)
				{
					i -= u->m_deque.Size();
					u = u->m_next;
				}

				// 見つかったブロックに対してのindexを入れてやる
				location.m_node = u;
				location.m_index = i;
			}
			else
			{
				auto u = m_dummy;
				int idx = m_size;

				// 後ろから遡っていく
				while (i < idx)
				{
					u = u->m_prev;
					idx -= u->m_deque.Size();
				}

				// idxはiを超えないブロック単位のサイズの合計となってる
				// なので、これをiから引くとindexになる
				location.m_node = u;
				location.m_index = i - idx;
			}
		}

		// 追加処理
		std::shared_ptr<Node> AddBefore(std::shared_ptr<Node> w)
		{
			std::shared_ptr<Node> u = std::make_shared<Node>(m_block);

			// w->prev, u, wのような順で挿入
			u->m_prev = w->m_prev;
			u->m_next = w;

			// wの前なので、prevに登録
			u->m_next->m_prev = u;

			// w->prevの後なので、nextに登録
			u->m_prev->m_next = u;

			return u;
		}

		// 要素の単純追加
		void Add(T x)
		{
			auto last = m_dummy->m_prev;

			// もしdequeが埋まってるなら、新しくノードを生成
			if (last == m_dummy || last->m_deque.Size() == m_block + 1)
			{
				last = AddBefore(m_dummy);
			}

			// 追加
			last->m_deque.Add(x);

			// Count Up
			m_size++;
		}

		// 削除処理
		void Remove(std::shared_ptr<Node> w)
		{
			// prev, w, next　-> prev, next にする
			w->m_prev->m_next = w->m_next;
			w->m_next->m_prev = w->m_prev;
			w.reset();
		}

		void Spread(std::shared_ptr<Node> u)
		{
			auto w = u;

			// 埋まってるノードの最後尾に行く
			// 埋まってるかの探索はblock分しかしてないので、block分だけ辿ればよい
			for (int j = 0; j < m_block; j++)
			{
				w = w->m_next;
			}

			// 最後尾にノードを足す
			w = AddBefore(w);

			// 各Blockを1つだけ空いた状態にする
			while (w != u)
			{
				// Blockの個数になるようにずらす(つまり、各ブロック1つ空きが出る状態にする)
				while (w->m_deque.Size() < m_block)
				{
					w->m_deque.Add(0, w->m_prev->m_deque.Remove(w->m_prev->m_deque.Size() - 1));
				}

				// 手前にずらす
				w = w->m_prev;
			}
		}

		void Gather(std::shared_ptr<Node> u)
		{
			auto w = u;

			// b個になるように調整
			// (b-1)個の箱がb個 -> b個の箱が(b-1)個 となるようにしてる
			for (int j = 0; j < m_block - 1; j++)
			{
				// b個になるまで後ろから詰めていく
				while (w->m_deque.Size() < m_block)
				{
					w->m_deque.Add(w->m_next->m_deque.Remove(0));
				}

				w = w->m_next;
			}

			// b-1個に圧縮したので、一つ空きが出る
			// なので一つ消す
			Remove(w);
		}

	protected:
		std::shared_ptr<Node> m_dummy;
		int m_size;
		int m_block;
	};
}
