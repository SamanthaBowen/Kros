#ifndef Unicorn_Utils_Slicing_sliced_array_proxy_hpp
#define Unicorn_Utils_Slicing_sliced_array_proxy_hpp

#include "Unicorn/Utils/array_proxy.hpp"
#include "slice.hpp"

namespace Unicorn::Utils
{
	template <typename T>
	class sliced_array_proxy
	{
		public:
			class const_iterator;
			class iterator;

			constexpr sliced_array_proxy(array_proxy<T> array, const slice &slice);

			constexpr iterator begin();
			constexpr iterator end();
		private:
			array_proxy<T> mArray;
			slice mSlice;
	};

	template <typename T, typename OutIter>
	constexpr OutIter copy
	(
		typename sliced_array_proxy<T>::const_iterator begin,
		typename sliced_array_proxy<T>::const_iterator end,
		OutIter destination
	);

	template <typename T, typename OutIter>
	constexpr typename sliced_array_proxy<T>::iterator copy
	(
		const T *begin,
		const T *end,
		typename sliced_array_proxy<T>::iterator destination
	);

	template <typename T>
	class sliced_array_proxy<T>::iterator
	{
		friend sliced_array_proxy;

		public:
			constexpr bool operator ==(const iterator &rhs) const;
			constexpr bool operator !=(const iterator &rhs) const;

			constexpr T &operator *() const;
			constexpr iterator &operator ++();
			constexpr iterator &operator +=(size_t i);
		private:
			T *mPtr;
			size_t mStride;
			size_t mSegmentLeft;
			size_t mSegment;

			constexpr iterator(T *ptr, size_t stride, size_t segmentLeft, size_t segment);
	};
	
	template <typename T>
	class sliced_array_proxy<T>::const_iterator
	{
		friend sliced_array_proxy;

		template <typename U, typename OutIter>
		friend OutIter copy
		(
			typename sliced_array_proxy<U>::const_iterator begin,
			typename sliced_array_proxy<U>::const_iterator end,
			OutIter destination
		);

		public:
			constexpr const_iterator(const iterator &other);

			constexpr bool operator ==(const const_iterator &rhs) const;
			constexpr bool operator !=(const const_iterator &rhs) const;

			constexpr const T &operator *() const;
			constexpr const_iterator &operator ++();
			constexpr const_iterator &operator +=(size_t i);
		private:
			const T *mPtr;
			size_t mStride;
			size_t mSegmentLeft;
			size_t mSegment;

			constexpr const_iterator(const T *ptr, size_t stride, size_t segmentLeft, size_t segment);
	};

	template <typename T>
	inline constexpr sliced_array_proxy<T>::iterator::iterator(T *ptr, size_t stride, size_t segmentLeft, size_t segment) :
		mPtr(ptr),
		mStride(stride),
		mSegmentLeft(segmentLeft),
		mSegment(segment)
	{
	}

	template <typename T>
	inline constexpr sliced_array_proxy<T>::const_iterator::const_iterator(const T *ptr, size_t stride, size_t segmentLeft, size_t segment) :
		mPtr(ptr),
		mStride(stride),
		mSegmentLeft(segmentLeft),
		mSegment(segment)
	{
	}

	template <typename T>
	constexpr bool sliced_array_proxy<T>::iterator::operator ==(const iterator &rhs) const
	{
		return
			mPtr == rhs.mPtr and
			mStride == rhs.mStride and
			mSegmentLeft == rhs.mSegmentLeft and
			mSegment == rhs.mSegment;
	}

	template <typename T>
	constexpr bool sliced_array_proxy<T>::iterator::operator !=(const iterator &rhs) const
	{
		return
			mPtr != rhs.mPtr or
			mStride != rhs.mStride or
			mSegmentLeft != rhs.mSegmentLeft or
			mSegment != rhs.mSegment;
	}

	template <typename T>
	inline constexpr T &sliced_array_proxy<T>::iterator::operator *() const
	{
		return *mPtr;
	}

	template <typename T>
	inline constexpr typename sliced_array_proxy<T>::iterator &sliced_array_proxy<T>::iterator::operator ++()
	{
		++mPtr;

		if (--mSegmentLeft <= 0)
		{
			mPtr += mStride;
			mSegmentLeft = mSegment;
		}

		return *this;
	}

	template <typename T>
	inline constexpr typename sliced_array_proxy<T>::iterator &sliced_array_proxy<T>::iterator::operator +=(size_t i)
	{
		if (mStride == 0)
			return mPtr += i;
		else
		{
			while (i > 0)
			{
				const auto dist = std::min(mSegmentLeft, i);

				mPtr += dist;
				mSegmentLeft -= dist;
				i -= dist;

				if (mSegmentLeft == 0)
				{
					mPtr += mStride;
					mSegmentLeft = mSegment;
				}
			}
		}
	}

	template <typename T>
	inline constexpr sliced_array_proxy<T>::const_iterator::const_iterator(const iterator &other) :
		mPtr(other.mPtr),
		mStride(other.mStride),
		mSegmentLeft(other.mSegmentLeft),
		mSegment(other.mSegment)
	{
	}

	template <typename T>
	constexpr bool sliced_array_proxy<T>::const_iterator::operator ==(const const_iterator &rhs) const
	{
		return
			mPtr == rhs.mPtr and
			mStride == rhs.mStride and
			mSegmentLeft == rhs.mSegmentLeft and
			mSegment == rhs.mSegment;
	}

	template <typename T>
	constexpr bool sliced_array_proxy<T>::const_iterator::operator !=(const const_iterator &rhs) const
	{
		return
			mPtr != rhs.mPtr or
			mStride != rhs.mStride or
			mSegmentLeft != rhs.mSegmentLeft or
			mSegment != rhs.mSegment;
	}

	template <typename T>
	inline constexpr const T &sliced_array_proxy<T>::const_iterator::operator *() const
	{
		return *mPtr;
	}

	template <typename T>
	inline constexpr typename sliced_array_proxy<T>::const_iterator &sliced_array_proxy<T>::const_iterator::operator ++()
	{
		++mPtr;

		if (--mSegmentLeft <= 0)
		{
			mPtr + mStride;
			mSegmentLeft = mSegment;
		}

		return *this;
	}

	template <typename T>
	inline constexpr sliced_array_proxy<T>::sliced_array_proxy(array_proxy<T> array, const slice &slice) :
		mArray(array),
		mSlice(slice)
	{
	}

	template <typename T>
	inline constexpr typename sliced_array_proxy<T>::iterator sliced_array_proxy<T>::begin()
	{
		return iterator(mSlice.begin(mArray.data()), mSlice.stride(), mSlice.segment(), mSlice.segment());
	}

	template <typename T>
	inline constexpr typename sliced_array_proxy<T>::iterator sliced_array_proxy<T>::end()
	{
		const auto stride = mSlice.stride();
		const auto segment = mSlice.segment();
		auto distance = std::min<size_t>(mArray.end() - mSlice.begin(mArray.data()), mSlice.end() - mSlice.begin());

		ssize_t segmentLeft = (ssize_t)segment - (distance % segment + stride);

		if (segmentLeft <= 0)
		{
			distance += stride - segmentLeft;
			segmentLeft = segment;
		}

		return iterator(mArray.data() + distance, stride, segmentLeft, segment);
	}

	template <typename T, typename OutIter>
	inline constexpr OutIter copy
	(
		typename sliced_array_proxy<T>::const_iterator begin,
		typename sliced_array_proxy<T>::const_iterator end,
		OutIter destination
	)
	{
		if ((begin.mStride == 0) and (end.mStride == 0))
			return std::copy(begin.mPtr, end.mPtr, destination);
		else
		{
			while (begin.mPtr < end.mPtr)
			{
				const auto dist = std::min(begin.mSegmentLeft, end.mPtr - begin.mPtr);

				destination = std::copy(begin.mPtr, begin.mPtr += dist, destination);
				begin += dist;
			}
		}
	}

	template <typename T, typename OutIter>
	constexpr typename sliced_array_proxy<T>::iterator copy
	(
		const T *begin,
		const T *end,
		typename sliced_array_proxy<T>::iterator destination
	)
	{
		if (destination.mStride == 0)
			return std::copy(begin, end, destination.mPtr);
		else
		{
			while (begin != end)
			{
				const auto dist = std::min(destination.mSegmentLeft, end - begin);

				std::copy(begin, begin + dist, destination.mPtr);
				begin += dist;
				destination += dist;
			}
		}
	}
}

#endif
