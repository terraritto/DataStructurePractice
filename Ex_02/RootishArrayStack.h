#pragma once
#include "ArrayStack.h"

namespace ODS::EX02
{
	template<class T>
	class RootishArrayStack
	{
	public:
		RootishArrayStack()
		{
			m_size = 0;
		}
		~RootishArrayStack() {}

		// 追加
		void Add(int i, T x)
		{
			int r = m_blocks.Size();
			if (r * (r + 1) / 2 < m_size + 1)
			{
				// ブロック内が埋まってるなら確保
				Grow();
			}

			// Count Up
			m_size++;

			for (int j = m_size - 1; i < j; j--)
			{
				// 配列を右にずらして開けるのと同じイメージ
				Set(j, Get(j - 1));
			}

			// 空いた場所に挿入
			Set(i, x);
		}

		// 削除
		T Remove(int i)
		{
			T x = Get(i);

			for (int j = i; j < m_size - 1; j++)
			{
				// 配列を左にずらして埋めてしまうのと同じイメージ
				Set(j, Get(j + 1));
			}

			// Count Down
			m_size--;

			int r = m_blocks.Size();
			if ((r - 2) * (r - 1) / 2 >= m_size)
			{
				// 一つ下のブロックよりも小さいサイズになったら、
				// 一番上のブロックは解放してしまう
				Shrink();
			}

			return x;
		}

		// 取得
		T Get(int i)
		{
			int block = IndexToBlockIndex(i);
			// blockの個数分引いた値がStart位置なので,blockの個数分を引く
			int j = i - block * (block + 1) / 2;
			// Getだとindex=0スタートなので、blockをそのまま渡せばOK
			return m_blocks.Get(block)[j];
		}

		// セット
		T Set(int i, T x)
		{
			int block = IndexToBlockIndex(i);
			// blockの個数分引いた値がStart位置なので,blockの個数分を引く
			int j = i - block * (block + 1) / 2;
			// Getだとindex=0スタートなので、blockをそのまま渡せばOK
			T y = m_blocks.Get(block)[j];
			m_blocks.Get(block)[j] = x;
			return y;
		}

		// Getter
		int Size() const
		{
			return m_size;
		}

		// 現在のBlock数の取得(debug用)
		int GetBlock()
		{
			return IndexToBlockIndex(m_size) + 1;
		}

	protected:
		// IndexをBlockのIndexに変換する
		int IndexToBlockIndex(int i)
		{
			// block内の数は等差数列よりn(n+1)/2でiまでの個数はi+1個
			// blockに全部収まると考えると n(n+1)/2 >= i+1,これを解く.
			// b^2 + 3b - 2i >= 0 となるが、b^2 + 3b -2i = 0として解くと,
			// b=(-3+sqrt(9+8i))/2,(-3-sqrt(9+8i))/2 となる.
			// 欲しいのは正の値かつbがこいつより大きければよいので、
			// b >= (-3 + sqrt(9+8i))/2を満たす最小の整数を考えれば良い.
			double db = (-3 + Sqrt(9 + 8 * i)) / 2.0;
			int b = static_cast<int>(Ceil(db));
			return b;
		}

		// 確保
		void Grow()
		{
			// 次のブロック分確保するだけ
			m_blocks.Add(m_blocks.Size(), std::move(std::make_shared<T[]>(m_blocks.Size() + 1)));
		}

		// 解放
		void Shrink()
		{
			int r = m_blocks.Size();

			// blockが最下層ではない+まだ空けられるblockがある
			// この二つを満たす場合は順に空けていく
			while (r > 0 && (r - 2) * (r - 1) / 2 >= m_size)
			{
				m_blocks.Remove(m_blocks.Size() - 1).reset();
				r--;
			}
		}

	protected:
		ArrayStack<std::shared_ptr<T[]>> m_blocks;
		int m_size;
	};
}
