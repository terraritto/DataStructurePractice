#pragma once
#include <Siv3D.hpp>

namespace ODS::EX02
{
	template<class T>
	class TArray
	{
	public:
		TArray(int length)
			: m_length(length)
		{
			m_data = std::make_unique<T[]>(m_length);
		}

		T& operator[](int i)
		{
			assert(0 <= i && i < m_length);
			return m_data[i];
		}

		TArray<T>& operator=(TArray<T>& value)
		{
			m_data.reset();

			// 代入後は機能しない想定
			m_data = std::move(value.m_data);
			m_length = value.m_length;
			value.m_length = 0;

			return *this;
		}

	public:
		int m_length;

	protected:
		std::unique_ptr<T[]> m_data;
	};
}
