#pragma once
#include "TArray.h"

namespace ODS::EX03
{
	template<class T>
	class BDeque
	{
	public:
		// 初回で固定する、それ以上はAllocしない
		BDeque(int b)
			: m_data(b + 1)
			, m_start(0)
			, m_size(0)
		{
		}
		~BDeque() {}

		// 追加
		void Add(int i, T x)
		{
			if (i < m_size / 2)
			{
				// 手前からの方が距離的に近い場合
				// スタート位置を左にずらしておく
				m_start = (m_start == 0) ? m_data.m_length - 1 : m_start - 1;

				for (int j = 0; j <= i - 1; j++)
				{
					// データを左にずらしてi番目を空けておく
					m_data[(m_start + j) % m_data.m_length] =
						m_data[(m_start + j + 1) % m_data.m_length];
				}
			}
			else
			{
				// 後ろ空の方が距離的に近い場合
				for (int j = m_size; i < j; j--)
				{
					// データを右にずらしてi番目を空けておく
					m_data[(m_start + j) % m_data.m_length] =
						m_data[(m_start + j - 1) % m_data.m_length];
				}
			}

			// 空いた場所に入れる
			m_data[(m_start + i) % m_data.m_length] = x;

			// データ数をCountUp
			m_size++;
		}

		bool Add(T x)
		{
			Add(Size(), x);
			return true;
		}

		// 削除
		T Remove(int i)
		{
			T current = m_data[m_start];

			if (i < m_size / 2)
			{
				// 手前からの方が距離的に近い場合
				for (int j = i; 0 < j; j--)
				{
					// データを右にずらしてi番目を潰す
					m_data[(m_start + j) % m_data.m_length] =
						m_data[(m_start + j - 1) % m_data.m_length];
				}

				// 全て右にずれたので、スタート位置もずらす
				m_start = (m_start + 1) % m_data.m_length;
			}
			else
			{
				// 後ろ空の方が距離的に近い場合
				for (int j = i; j < m_size - 1; j++)
				{
					// データを左にずらしてi番目を潰す
					m_data[(m_start + j) % m_data.m_length] =
						m_data[(m_start + j + 1) % m_data.m_length];
				}
			}

			// データ数をCountDown
			m_size--;

			// 消したものを返す
			return current;
		}

		// 取得
		T Get(int i)
		{
			// start位置からのOffsetで算出
			return m_data[(m_start + i) % m_data.m_length];
		}

		// セット
		T Set(int i, T x)
		{
			// start位置からのOffsetで算出
			T y = m_data[(m_start + i) % m_data.m_length];
			m_data[(m_start + i) % m_data.m_length] = x;
			return y;
		}

		// Getter
		int Size() const
		{
			return m_size;
		}

	protected:
		TArray<T> m_data;
		int m_start;
		int m_size;
	};
}
