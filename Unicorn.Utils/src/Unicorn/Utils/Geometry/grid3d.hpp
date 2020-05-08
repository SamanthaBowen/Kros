#ifndef Unicorn_Utils_Geometry_grid3d_hpp
#define Unicorn_Utils_Geometry_grid3d_hpp

#include <vector>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

namespace Unicorn::Utils::Geometry
{
	template <typename T>
	class grid3d
	{
		public:
			grid3d(const grid3d &other);
			grid3d(grid3d &&other);

			grid3d(size_t width, size_t height, size_t depth);
			grid3d(size_t width, size_t height, size_t depth, const T &value);
			grid3d(boost::qvm::vec<size_t, 3> size);
			grid3d(boost::qvm::vec<size_t, 3> size, const T &value);

			T &operator [](boost::qvm::vec<size_t, 3> index) &;
			const T &operator [](boost::qvm::vec<size_t, 3> index) const&;
			T &&operator [](boost::qvm::vec<size_t, 3> index) &&;

			T &at(size_t x, size_t y, size_t z) &;
			const T &at(size_t x, size_t y, size_t z) const&;
			T &&at(size_t x, size_t y, size_t z) &&;
			T &at(boost::qvm::vec<size_t, 3> index) &;
			const T &at(boost::qvm::vec<size_t, 3> index) const&;
			T &&at(boost::qvm::vec<size_t, 3> index) &&;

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
