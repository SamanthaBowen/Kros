/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Utils_Collections_dynamic_array_hpp
#define Kros_Utils_Collections_dynamic_array_hpp

#include <array>
#include <vector>

namespace Kros::Utils
{
	template <typename T, size_t Dimensions = 1>
	class dynamic_array
	{
		public:
			using allocator_type = std::allocator<T>;
			using iterator = typename std::vector<T, allocator_type>::iterator;
			using const_iterator = typename std::vector<T, allocator_type>::const_iterator;

			dynamic_array(const dynamic_array &other);
			dynamic_array(dynamic_array &&other);

			dynamic_array(std::array<size_t, Dimensions> lengths);
			dynamic_array(std::array<size_t, Dimensions> lengths, const T &value);

			template <typename... SizesT>
			dynamic_array(SizesT... lengths);

			T &operator [](std::array<size_t, Dimensions> index) &;
			const T &operator [](std::array<size_t, Dimensions> index) const&;
			T &&operator [](std::array<size_t, Dimensions> index) &&;

			T &at(std::array<size_t, Dimensions> index) &;
			const T &at(std::array<size_t, Dimensions> index) const&;
			T &&at(std::array<size_t, Dimensions> index) &&;

			template <typename... IndexesT>
			T &at(IndexesT... indexes) &;

			template <typename... IndexesT>
			const T &at(IndexesT... indexes) const&;

			template <typename... IndexesT>
			T &&at(IndexesT... indexes) &&;

			size_t size() const;
			std::array<size_t, Dimensions> lengths() const;
			size_t length(size_t dimension) const;
			size_t scalar_index(std::array<size_t, Dimensions> index) const;

			iterator begin() noexcept;
			const_iterator begin() const noexcept;
			const_iterator cbegin() const noexcept;

			iterator end() noexcept;
			const_iterator end() const noexcept;
			const_iterator cend() const noexcept;
		private:
			std::vector<T, allocator_type> mData;
			std::array<size_t, Dimensions> mShape;
	};

	template <typename T, size_t D>
	inline dynamic_array<T, D>::dynamic_array(const dynamic_array &other) :
		mData(other.mData),
		mShape(other.mShape)
	{
	}

	template <typename T, size_t D>
	inline dynamic_array<T, D>::dynamic_array(dynamic_array &&other) :
		mData(std::move(other.mData)),
		mShape(other.mShape)
	{
		std:fill_n(other.mShape.data(), D, 0);
	}

	namespace detail
	{
		template <size_t L>
		constexpr size_t Product(std::array<size_t, L> a)
		{
			size_t product = 1;

			for (size_t i = 0; i < a.count(); i++)
				product *= a[i];

			return product;
		}

		template <size_t I, size_t L>
		constexpr size_t ToSingleIndex(std::array<size_t, L> index, std::array<size_t, L> shape)
		{
			if constexpr (I == L)
				return 0;
			else
				return std::get<I>(index) + std::get<I>(shape) * ToSingleIndex<I + 1>(index, shape);
		}

		template <size_t L>
		constexpr size_t ToSingleIndex(std::array<size_t, L> index, std::array<size_t, L> shape)
		{
			return ToSingleIndex<0>(index, shape);
		}
	}

	template <typename T, size_t D>
	inline dynamic_array<T, D>::dynamic_array(std::array<size_t, D> lengths) :
		mData(detail::Product(lengths)),
		mShape(lengths)
	{
	}

	template <typename T, size_t D>
	inline dynamic_array<T, D>::dynamic_array(std::array<size_t, D> lengths, const T &value) :
		mData(detail::Product(lengths), value),
		mShape(lengths)
	{
	}

	template <typename T, size_t D>
	template <typename... SizesT>
	inline dynamic_array<T, D>::dynamic_array(SizesT... lengths) :
		mData((lengths * ... * 1)),
		mShape({ lengths... })
	{
	}

	template <typename T, size_t D>
	inline T &dynamic_array<T, D>::operator [](std::array<size_t, D> index) &
	{
		return mData[scalar_index(index)];
	}

	template <typename T, size_t D>
	inline const T &dynamic_array<T, D>::operator [](std::array<size_t, D> index) const&
	{
		return mData[scalar_index(index)];
	}

	template <typename T, size_t D>
	inline T &&dynamic_array<T, D>::operator [](std::array<size_t, D> index) &&
	{
		return std::move(mData[scalar_index(index)]);
	}

	template <typename T, size_t D>
	inline T &dynamic_array<T, D>::at(std::array<size_t, D> index) &
	{
		return mData.at(scalar_index(index));
	}

	template <typename T, size_t D>
	inline const T &dynamic_array<T, D>::at(std::array<size_t, D> index) const&
	{
		return mData.at(scalar_index(index));
	}

	template <typename T, size_t D>
	inline T &&dynamic_array<T, D>::at(std::array<size_t, D> index) &&
	{
		return std::move(mData.at(scalar_index(index)));
	}

	template <typename T, size_t D>
	template <typename... IndexesT>
	inline T &dynamic_array<T, D>::at(IndexesT... indexes) &
	{
		return at({ indexes... });
	}

	template <typename T, size_t D>
	template <typename... IndexesT>
	inline const T &dynamic_array<T, D>::at(IndexesT... indexes) const&
	{
		return at({ indexes... });
	}

	template <typename T, size_t D>
	template <typename... IndexesT>
	inline T &&dynamic_array<T, D>::at(IndexesT... indexes) &&
	{
		return std::move(*this).at({ indexes... });
	}

	template <typename T, size_t D>
	inline size_t dynamic_array<T, D>::size() const
	{
		return mData.size();
	}

	template <typename T, size_t D>
	inline std::array<size_t, D> dynamic_array<T, D>::lengths() const
	{
		return mShape;
	}

	template <typename T, size_t D>
	inline size_t dynamic_array<T, D>::length(size_t dimension) const
	{
		return mShape.at(dimension);
	}

	template <typename T, size_t D>
	inline size_t dynamic_array<T, D>::scalar_index(std::array<size_t, D> index) const
	{
		return detail::ToSingleIndex(index, mShape);
	}

	template <typename T, size_t D>
	inline typename dynamic_array<T, D>::iterator dynamic_array<T, D>::begin() noexcept
	{
		return mData.begin();
	}

	template <typename T, size_t D>
	inline typename dynamic_array<T, D>::const_iterator dynamic_array<T, D>::begin() const noexcept
	{
		return mData.begin();
	}

	template <typename T, size_t D>
	inline typename dynamic_array<T, D>::const_iterator dynamic_array<T, D>::cbegin() const noexcept
	{
		return mData.cbegin();
	}

	template <typename T, size_t D>
	inline typename dynamic_array<T, D>::iterator dynamic_array<T, D>::end() noexcept
	{
		return mData.end();
	}

	template <typename T, size_t D>
	inline typename dynamic_array<T, D>::const_iterator dynamic_array<T, D>::end() const noexcept
	{
		return mData.end();
	}

	template <typename T, size_t D>
	inline typename dynamic_array<T, D>::const_iterator dynamic_array<T, D>::cend() const noexcept
	{
		return mData.cend();
	}
}

#endif
