#pragma once
#include "TArray.h"

namespace ODS::EX02
{
	// 前方宣言
	template<class T>
	class DualArrayDeque;

	template<class T>
	class ArrayStack
	{
	public:
		ArrayStack()
			: m_data(1)
			, m_size(0)
		{
		}
		~ArrayStack() {}

		// 追加
		void Add(int i, T x)
		{
			// 足りてないなら確保
			if (m_size + 1 > m_data.m_length)
			{
				Resize();
			}

			// 右にずらしてi番目を開ける
			for (int j = m_size; i < j; j--)
			{
				m_data[j] = m_data[j - 1];
			}

			// 開けた部分に代入
			m_data[i] = x;

			// データ数をCountUp
			m_size++;
		}

		// 削除
		T Remove(int i)
		{
			T current = m_data[i];

			// 配列内を左シフトして消す
			for (int j = i; j < m_size - 1; j++)
			{
				m_data[j] = m_data[j + 1];
			}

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
		T Get(int i)
		{
			return m_data[i];
		}

		int Size() const { return m_size; }

		// Setter
		T Set(int i, T x)
		{
			T y = m_data[i];
			m_data[i] = x;

			// 以前の値を返す
			return y;
		}

	protected:
		// サイズ変更
		void Resize()
		{
			// 2倍確保して代入
			TArray<T> temp(Max(2 * m_size, 1));
			for (int i = 0; i < m_size; i++)
			{
				temp[i] = m_data[i];
			}
			m_data = temp;
		}

	protected:
		TArray<T> m_data;
		int m_size;

		friend class DualArrayDeque<T>;
	};
}
