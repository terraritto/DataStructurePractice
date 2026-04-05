#pragma once
#include "TArray.h"
#include "ArrayStack.h"

namespace ODS::EX05
{
	template<class T>
	class ChainedHashtable
	{
	protected:
		using List = ArrayStack<T>;

	public:
		ChainedHashtable()
			: m_table(2)
			, m_size(0)
			, m_dim(1)
			, m_null(INT_MIN)
			, m_z(RandomInt32() | 1) // ランダムな奇数
		{}

		// 追加
		bool Add(T x)
		{
			// 既にある場合は追加しない
			if (Find(x) != m_null) { return false;}

			// サイズ的に収まらない場合はテーブルをリサイズする
			if (m_size + 1 > m_table.m_length) { Resize(); }

			// 追加
			m_table[Hash(x)].Add(x);

			// Count Up
			m_size++;

			return true;
		}

		// 削除
		T Remove(T x)
		{
			// ハッシュを計算
			int j = Hash(x);

			// 同じHash値の位置にある配列を探索
			for (int i = 0; i < m_table[j].Size(); i++)
			{
				// 同じ値のものを見つけたら、削除して終了
				T y = m_table[j].Get(i);
				if (x == y)
				{
					m_table[j].Remove(i);
					m_size--;
					return y;
				}
			}

			// ない場合
			return m_null;
		}

		// 探索
		T Find(T x)
		{
			int j = Hash(x);
			for (int i = 0; i < m_table[j].Size(); i++)
			{
				// 見つかったらその値を返すだけ
				if (x == m_table[j].Get(i))
				{
					return m_table[j].Get(i);
				}
			}

			return m_null;
		}

		// クリア
		void Clear()
		{
			m_size = 0;
			m_dim = 1;
			TArray<List> b(2);
			m_table = b;
		}

		int Size() { return m_size; }

	protected:
		void Resize()
		{
			m_dim = 1;

			// サイズを超える最小の2^dを計算
			while ((1 << m_dim) <= m_size) { m_dim++; }

			// 新しいTableに登録
			TArray<List> newTable{ 1 << m_dim };
			for (int i = 0; i < m_table.m_length; i++)
			{
				for (int j = 0; j < m_table[i].Size(); j++)
				{
					T x = m_table[i].Get(j);
					newTable[Hash(x)].Add(x);
				}
			}

			// 差し替え
			m_table = newTable;
		}

		// 乗算ハッシュ法
		int Hash(T x)
		{
			// 実際xは型が複合的なので何かしら変換が必要だが、
			// 今回はそこまで複雑なものは使用しない想定
			return (static_cast<unsigned>(m_z * x)) >> (m_w - m_dim);
		}

	protected:
		T m_null;
		int m_size;
		int m_dim; // テーブルサイズが2^dとしたときの次数
		const int m_w = 32; // intのビット数 4byte=32bitとしておく
		int m_z; // 奇数からランダムに選ぶ数
		TArray<List> m_table;
	};
}
