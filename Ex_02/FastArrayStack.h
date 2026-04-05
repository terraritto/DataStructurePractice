#pragma once
#include "TArray.h"

namespace ODS::EX02
{
	template<class T>
	class FastArrayStack
	{
	public:
		FastArrayStack()
			: m_data(1)
			, m_size(0)
		{
		}
		~FastArrayStack() {}

		// 追加
		void Add(int i, T x)
		{
			if (m_size + 1 > m_data.m_length)
			{
				Resize();
			}

			// copy関数を使って後ろから書き込み
			std::copy_backward((&m_data[0]) + i, (&m_data[0]) + m_size, (&m_data[0]) + m_size + 1);

			m_data[i] = x;
			m_size++;
		}

		// 削除
		T Remove(int i)
		{
			T current = m_data[i];

			// copy関数を使って書き込み
			std::copy((&m_data[0]) + i + 1, (&m_data[0]) + m_size, (&m_data[0]) + i);

			m_size--;
			if (m_data.m_length >= 3 * m_size)
			{
				Resize();
			}

			return current;
		}

		// Getter
		T Get(int i)
		{
			return m_data[i];
		}
		int Size() { return m_size; }

		// Setter
		T Set(int i, T x)
		{
			T y = m_data[i];
			m_data[i] = x;

			return y;
		}

	protected:
		// サイズ変更
		void Resize()
		{
			TArray<T> temp(Max(2 * m_size, 1));

			// copy関数を使って書き込み
			std::copy((&m_data[0]), (&m_data[0]) + m_size, &temp[0]);
			m_data = temp;
		}

	protected:
		TArray<T> m_data;
		int m_size;
	};
}
