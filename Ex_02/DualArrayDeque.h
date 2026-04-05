#pragma once
#include "ArrayStack.h"

namespace ODS::EX02
{
	template<class T>
	class DualArrayDeque
	{
	public:
		DualArrayDeque()
		{
		}
		~DualArrayDeque() {}

		// 追加
		void Add(int i, T x)
		{
			// 位置に応じて前か後ろかを決定後に追加
			if (i < m_front.Size())
			{
				m_front.Add(m_front.Size() - i, x);
			}
			else
			{
				m_back.Add(i - m_front.Size(), x);
			}

			// 調整
			Balance();
		}

		// 削除
		T Remove(int i)
		{
			T current;

			// 前後どちらなのかを決定後削除
			if (i < m_front.Size())
			{
				current = m_front.Remove(m_front.Size() - i - 1);
			}
			else
			{
				current = m_back.Remove(i - m_front.Size());
			}

			// 調整
			Balance();

			// 消したものを返す
			return current;
		}

		// 取得
		T Get(int i)
		{
			if (i < m_front.Size())
			{
				// front内に収まってる場合
				// 後ろから先頭に埋めるので、配列の後ろを先頭にするように取得
				return m_front.Get(m_front.Size() - i - 1);
			}
			else
			{
				// frontをあふれる場合、backにデータが入ってる
				// こちらは先頭から入ってるので、先頭のindexが0からなるように調整して取得
				return m_back.Get(i - m_front.Size());
			}
		}

		// セット
		T Set(int i, T x)
		{
			if (i < m_front.Size())
			{
				// front内に収まってる場合
				// 後ろから先頭に埋めるので、配列の後ろを先頭にしてセット
				return m_front.Set(m_front.Size() - i - 1, x);
			}
			else
			{
				// frontをあふれる場合、backにデータが入ってる
				// こちらは先頭から入ってるので、先頭のindexが0からなるように調整してセット
				return m_back.Set(i - m_front.Size(), x);
			}
		}

		// Getter
		int Size() const
		{
			return m_front.Size() + m_back.Size();
		}

	protected:
		// データ調整
		void Balance()
		{
			int frontSize = m_front.Size();
			int backSize = m_back.Size();

			// 前と後ろで三倍の差がついていない場合は処理しない
			// そこまでの差がなければデータが均等に分けられているという判断
			if (!(3 * frontSize < backSize || 3 * backSize < frontSize))
			{
				return;
			}

			// 半分を算出
			int fullSize = frontSize + backSize;
			int halfSize = fullSize / 2;

			// 前に半分詰めたデータを用意
			TArray<T> tempFront{ Max(2 * halfSize, 1) };
			const int nextFrontSize = halfSize;
			for (int i = 0; i < nextFrontSize; i++)
			{
				// Getで取得して後方から詰めていく
				// ただあくまで先頭はindex=0になるようにする
				// (でないとTArrayのアクセス的に範囲外になる)
				tempFront[halfSize - i - 1] = Get(i);
			}

			// 後に半分詰めたデータを用意
			TArray<T> tempBack{ Max(2 * halfSize, 1) };
			const int nextBackSize = fullSize - halfSize;
			for (int i = 0; i < nextBackSize; i++)
			{
				// Getで取得して前方から詰めていく
				tempBack[i] = Get(halfSize + i);
			}

			//最後にデータを設定
			m_front.m_data = tempFront;
			m_front.m_size = nextFrontSize;
			m_back.m_data = tempBack;
			m_back.m_size = nextBackSize;
		}

	protected:
		ArrayStack<T> m_front;
		ArrayStack<T> m_back;
	};
}
