#pragma once
#include "TArray.h"

namespace ODS::EX02
{
	template<class T>
	class ArrayQueue
	{
	public:
		ArrayQueue()
			: m_data(1)
			, m_start(0)
			, m_size(0)
		{
		}
		~ArrayQueue() {}

		// 追加
		void Add(T x)
		{
			// 足りてないなら確保
			if (m_size + 1 > m_data.m_length)
			{
				Resize();
			}

			// スタート位置を考慮しつつ、追加
			// リングバッファのようなものなので、ずらしはしなくてよい
			m_data[(m_start + m_size) % m_data.m_length] = x;

			// データ数をCountUp
			m_size++;
		}

		// 削除
		T Remove()
		{
			T current = m_data[m_start];

			// リングバッファであることを考慮しつつ、
			// +1でずらすだけでOK
			m_start = (m_start + 1) % m_data.m_length;

			// データ数をCountDown
			m_size--;

			// 余りにも小さい場合は無駄を減らすためshrink
			if (m_data.m_length >= 3 * m_size)
			{
				Resize();
			}

			// 消したものを返す
			return current;
		}

		// Getter
		int Size() const
		{
			return m_size;
		}

	protected:
		// サイズ変更
		void Resize()
		{
			// 2倍確保して代入
			TArray<T> temp(Max(2 * m_size, 1));
			for (int i = 0; i < m_size; i++)
			{
				// リングバッファを考慮しつつ、先頭になるように入れる
				temp[i] = m_data[(m_start + i) % m_data.m_length];
			}
			m_data = temp;

			// データが先頭になったので0にしておく
			m_start = 0;
		}

	protected:
		TArray<T> m_data;
		int m_start;
		int m_size;
	};
}
