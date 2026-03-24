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

#ifndef Kros_Utils_Geometry_grid3d_hpp
#define Kros_Utils_Geometry_grid3d_hpp

#include <vector>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

namespace Kros::Utils::Geometry
{
	/*!
		\brief A 3D array where elements are assumed to be laid out in 3D space.

		It is recommended to use the right-hand convention where positive X is rightwards, positive Y is upwards, and positive Z is backwards.

		\tparam T The element type.
	*/
	template <typename T>
	class grid3d
	{
		public:
			grid3d(const grid3d &other);
			grid3d(grid3d &&other);

			/*!
				\brief Construct with a specified size.
			*/
			grid3d(size_t width, size_t height, size_t depth);

			/*!
				\brief Construct with a specified size and filled value.

				\param value The value to fill the entire grid with.
			*/
			grid3d(size_t width, size_t height, size_t depth, const T &value);

			/*!
				\brief Construct with a specified size.
			*/
			grid3d(boost::qvm::vec<size_t, 3> size);

			/*!
				\brief Construct with a specified size and filled value.

				\param size The size of the grid.
				\param value The value to fill the entire grid with.
			*/
			grid3d(boost::qvm::vec<size_t, 3> size, const T &value);

			/*!
				\brief Access the element at the given position or index.

				The X of the index must be within the range of [0, width).
				The Y of the index must be within the range of [0, height).
				The Z of the index must be within the range of [0, depth).

				Undefined behaviour occurs if the index is out of range.
			*/
			T &operator [](boost::qvm::vec<size_t, 3> index) &;

			/*!
				\brief Access the element at the given position or index.

				The X of the index must be within the range of [0, width).
				The Y of the index must be within the range of [0, height).
				The Z of the index must be within the range of [0, depth).

				Undefined behaviour occurs if the index is out of range.
			*/
			const T &operator [](boost::qvm::vec<size_t, 3> index) const&;

			/*!
				\brief Access the element at the given position or index.

				The X of the index must be within the range of [0, width).
				The Y of the index must be within the range of [0, height).
				The Z of the index must be within the range of [0, depth).

				Undefined behaviour occurs if the index is out of range.
			*/
			T &&operator [](boost::qvm::vec<size_t, 3> index) &&;

			/*!
				\brief Access the element at the given position or index.

				An exception is thrown if the index is out of range.

				\param x The X of the index, which must be within the range of [0, width).
				\param y The Y of the index, which must be within the range of [0, width).
				\param z The Z of the index, which must be within the range of [0, width).
			*/
			T &at(size_t x, size_t y, size_t z) &;

			/*!
				\brief Access the element at the given position or index.

				An exception is thrown if the index is out of range.

				\param x The X of the index, which must be within the range of [0, width).
				\param y The Y of the index, which must be within the range of [0, width).
				\param z The Z of the index, which must be within the range of [0, width).
			*/
			const T &at(size_t x, size_t y, size_t z) const&;

			/*!
				\brief Access the element at the given position or index.

				An exception is thrown if the index is out of range.

				\param x The X of the index, which must be within the range of [0, width).
				\param y The Y of the index, which must be within the range of [0, width).
				\param z The Z of the index, which must be within the range of [0, width).
			*/
			T &&at(size_t x, size_t y, size_t z) &&;

			/*!
				\brief Access the element at the given position or index.

				The X of the index must be within the range of [0, width).
				The Y of the index must be within the range of [0, height).
				The Z of the index must be within the range of [0, depth).

				An exception is thrown if the index is out of range.
			*/
			T &at(boost::qvm::vec<size_t, 3> index) &;

			/*!
				\brief Access the element at the given position or index.

				The X of the index must be within the range of [0, width).
				The Y of the index must be within the range of [0, height).
				The Z of the index must be within the range of [0, depth).

				An exception is thrown if the index is out of range.
			*/
			const T &at(boost::qvm::vec<size_t, 3> index) const&;

			/*!
				\brief Access the element at the given position or index.

				The X of the index must be within the range of [0, width).
				The Y of the index must be within the range of [0, height).
				The Z of the index must be within the range of [0, depth).

				An exception is thrown if the index is out of range.
			*/
			T &&at(boost::qvm::vec<size_t, 3> index) &&;

			// TODO: Should size function return total size_t and have a sizes functions that is vec<size_t, 3>?
			boost::qvm::vec<size_t, 3> size() const;
		private:
			std::vector<T> mElements;
			size_t mWidth;
			size_t mHeight;
			size_t mDepth;
	};

	template <typename T>
	inline grid3d<T>::grid3d(const grid3d &other) :
		mElements(other.mElements),
		mWidth(other.mWidth)
	{
	}

	template <typename T>
	inline grid3d<T>::grid3d(grid3d &&other) :
		mElements(std::move(other.mElements)),
		mWidth(std::exchange(other.mWidth, 0)),
		mHeight(std::exchange(other.mHeight, 0)),
		mDepth(std::exchange(other.mDepth, 0))
	{
	}

	template <typename T>
	inline grid3d<T>::grid3d(size_t width, size_t height, size_t depth) :
		mElements(width * height * depth),
		mWidth(width),
		mHeight(height),
		mDepth(depth)
	{
	}

	template <typename T>
	inline grid3d<T>::grid3d(size_t width, size_t height, size_t depth, const T &value) :
		mElements(width * height * depth, value),
		mWidth(width),
		mHeight(height),
		mDepth(depth)
	{
	}

	template <typename T>
	inline grid3d<T>::grid3d(boost::qvm::vec<size_t, 3> size) :
		grid3d(X(size), Y(size), Z(size))
	{
	}

	template <typename T>
	inline grid3d<T>::grid3d(boost::qvm::vec<size_t, 3> size, const T &value) :
		grid3d(X(size), Y(size), Z(size), value)
	{
	}

	template <typename T>
	inline T &grid3d<T>::operator [](boost::qvm::vec<size_t, 3> index) &
	{
		return mElements[X(index) + mWidth * Y(index) + mWidth * mHeight * Z(index)];
	}

	template <typename T>
	inline const T &grid3d<T>::operator [](boost::qvm::vec<size_t, 3> index) const&
	{
		return mElements[X(index) + mWidth * Y(index) + mWidth * mHeight * Z(index)];
	}

	template <typename T>
	inline T &&grid3d<T>::operator [](boost::qvm::vec<size_t, 3> index) &&
	{
		return std::move(mElements[X(index) + mWidth * Y(index) + mWidth * mHeight * Z(index)]);
	}

	template <typename T>
	inline T &grid3d<T>::at(size_t x, size_t y, size_t z) &
	{
		// TODO: Check if x and y are in range.
		return mElements.at(x + mWidth * y + mWidth * mHeight * z);
	}

	template <typename T>
	inline const T &grid3d<T>::at(size_t x, size_t y, size_t z) const&
	{
		// TODO: Check if x and y are in range.
		return mElements.at(x + mWidth * y + mWidth * mHeight * z);
	}

	template <typename T>
	inline T &&grid3d<T>::at(size_t x, size_t y, size_t z) &&
	{
		// TODO: Check if x and y are in range.
		return std::move(mElements.at(x + mWidth * y + mWidth * mHeight * z));
	}

	template <typename T>
	inline T &grid3d<T>::at(boost::qvm::vec<size_t, 3> index) &
	{
		return at(X(index), Y(index), Z(index));
	}

	template <typename T>
	inline const T &grid3d<T>::at(boost::qvm::vec<size_t, 3> index) const&
	{
		return at(X(index), Y(index), Z(index));
	}

	template <typename T>
	inline T &&grid3d<T>::at(boost::qvm::vec<size_t, 3> index) &&
	{
		return std::move(*this).at(X(index), Y(index), Z(index));
	}

	template <typename T>
	inline boost::qvm::vec<size_t, 3> grid3d<T>::size() const
	{
		return { mWidth, mHeight, mDepth };
	}
}

#endif
