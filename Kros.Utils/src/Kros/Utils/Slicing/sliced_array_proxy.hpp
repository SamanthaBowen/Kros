#ifndef Unicorn_Utils_Slicing_sliced_array_proxy_hpp
#define Unicorn_Utils_Slicing_sliced_array_proxy_hpp

#include "Unicorn/Utils/array_proxy.hpp"
#include "slice.hpp"

namespace Unicorn::Utils
{
	namespace detail
	{
		template <typename T>
		class sliced_array_proxy_const_iterator;

		template <typename T>
		class sliced_array_proxy_iterator;

		template <typename T, typename OutIter>
		constexpr OutIter copy
		(
			sliced_array_proxy_const_iterator<T> begin,
			sliced_array_proxy_const_iterator<T> end,
			OutIter destination
		);

		template <typename T, typename OutIter>
		constexpr OutIter copy
		(
			sliced_array_proxy_iterator<T> begin,
			sliced_array_proxy_iterator<T> end,
			OutIter destination
		);

		template <typename T>
		constexpr sliced_array_proxy_iterator<T> copy
		(
			const T *begin,
			const T *end,
			sliced_array_proxy_iterator<T> destination
		);
	}
	
	/*!
		\ingroup Unicorn_Cpp_Utils
		\brief Represents a slice of an array created using a slice.
	*/
	template <typename T>
	class sliced_array_proxy
	{
		public:
			using const_iterator =	detail::sliced_array_proxy_const_iterator<T>;
			using iterator =		detail::sliced_array_proxy_iterator<T>;

			constexpr sliced_array_proxy(array_proxy<T> array, const slice &slice);

			constexpr iterator begin();
			constexpr iterator end();
			constexpr size_t size() const;
		private:
			array_proxy<T> mArray;
			slice mSlice;
	};

	namespace detail
	{
		template <typename T>
		class sliced_array_proxy_iterator
		{
			friend sliced_array_proxy_const_iterator<T>;
			friend Utils::sliced_array_proxy<T>;

			template <typename U>
			friend constexpr sliced_array_proxy_iterator<U> copy
			(
				const U *begin,
				const U *end,
				sliced_array_proxy_iterator<U> destination
			);

			public:
				constexpr explicit operator T *() const;

				constexpr bool operator ==(const sliced_array_proxy_iterator &rhs) const;
				constexpr bool operator !=(const sliced_array_proxy_iterator &rhs) const;

				constexpr T &operator *() const;
				constexpr T *operator ->() const;
				constexpr sliced_array_proxy_iterator &operator ++();
				constexpr sliced_array_proxy_iterator &operator +=(size_t i);
			private:
				T *mPtr;
				size_t mStride;
				size_t mSegmentLeft;
				size_t mSegment;

				constexpr sliced_array_proxy_iterator(T *ptr, size_t stride, size_t segmentLeft, size_t segment);
		};

		template <typename T>
		class sliced_array_proxy_const_iterator
		{
			friend Utils::sliced_array_proxy<T>;

			template <typename U, typename OutIter>
			friend constexpr OutIter copy
			(
				sliced_array_proxy_const_iterator<U> begin,
				sliced_array_proxy_const_iterator<U> end,
				OutIter destination
			);

			public:
				constexpr sliced_array_proxy_const_iterator(const sliced_array_proxy_iterator<T> &other);

				constexpr explicit operator const T *() const;

				constexpr bool operator ==(const sliced_array_proxy_const_iterator &rhs) const;
				constexpr bool operator !=(const sliced_array_proxy_const_iterator &rhs) const;

				constexpr const T &operator *() const;
				constexpr const T *operator ->() const;
				constexpr sliced_array_proxy_const_iterator &operator ++();
				constexpr sliced_array_proxy_const_iterator &operator +=(size_t i);
			private:
				const T *mPtr;
				size_t mStride;
				size_t mSegmentLeft;
				size_t mSegment;

				constexpr sliced_array_proxy_const_iterator(const T *ptr, size_t stride, size_t segmentLeft, size_t segment);
		};

		template <typename T>
		inline constexpr sliced_array_proxy_iterator<T>::sliced_array_proxy_iterator
		(T *ptr, size_t stride, size_t segmentLeft, size_t segment) :
			mPtr(ptr),
			mStride(stride),
			mSegmentLeft(segmentLeft),
			mSegment(segment)
		{
		}

		template <typename T>
		inline constexpr sliced_array_proxy_const_iterator<T>::sliced_array_proxy_const_iterator
		(const T *ptr, size_t stride, size_t segmentLeft, size_t segment) :
			mPtr(ptr),
			mStride(stride),
			mSegmentLeft(segmentLeft),
			mSegment(segment)
		{
		}

		template <typename T>
		constexpr sliced_array_proxy_iterator<T>::operator T *() const
		{
			return mPtr;
		}

		template <typename T>
		constexpr sliced_array_proxy_const_iterator<T>::operator const T *() const
		{
			return mPtr;
		}

		template <typename T>
		constexpr bool sliced_array_proxy_iterator<T>::operator ==(const sliced_array_proxy_iterator &rhs) const
		{
			return
				mPtr == rhs.mPtr and
				mStride == rhs.mStride and
				mSegmentLeft == rhs.mSegmentLeft and
				mSegment == rhs.mSegment;
		}

		template <typename T>
		constexpr bool sliced_array_proxy_iterator<T>::operator !=(const sliced_array_proxy_iterator &rhs) const
		{
			return
				mPtr != rhs.mPtr or
				mStride != rhs.mStride or
				mSegmentLeft != rhs.mSegmentLeft or
				mSegment != rhs.mSegment;
		}

		template <typename T>
		constexpr bool sliced_array_proxy_const_iterator<T>::operator ==(const sliced_array_proxy_const_iterator &rhs) const
		{
			return
				mPtr == rhs.mPtr and
				mStride == rhs.mStride and
				mSegmentLeft == rhs.mSegmentLeft and
				mSegment == rhs.mSegment;
		}

		template <typename T>
		constexpr bool sliced_array_proxy_const_iterator<T>::operator !=(const sliced_array_proxy_const_iterator &rhs) const
		{
			return
				mPtr != rhs.mPtr or
				mStride != rhs.mStride or
				mSegmentLeft != rhs.mSegmentLeft or
				mSegment != rhs.mSegment;
		}

		template <typename T>
		inline constexpr T &sliced_array_proxy_iterator<T>::operator *() const
		{
			return *mPtr;
		}

		template <typename T>
		inline constexpr const T &sliced_array_proxy_const_iterator<T>::operator *() const
		{
			return *mPtr;
		}

		template <typename T>
		inline constexpr T *sliced_array_proxy_iterator<T>::operator ->() const
		{
			return mPtr;
		}

		template <typename T>
		inline constexpr const T *sliced_array_proxy_const_iterator<T>::operator ->() const
		{
			return mPtr;
		}

		template <typename T>
		inline constexpr sliced_array_proxy_iterator<T> &sliced_array_proxy_iterator<T>::operator ++()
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
		inline constexpr sliced_array_proxy_const_iterator<T> &sliced_array_proxy_const_iterator<T>::operator ++()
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
		inline constexpr sliced_array_proxy_iterator<T> &sliced_array_proxy_iterator<T>::operator +=(size_t i)
		{
			if (mStride == 0)
				mPtr += i;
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

			return *this;
		}

		template <typename T>
		inline constexpr sliced_array_proxy_const_iterator<T> &sliced_array_proxy_const_iterator<T>::operator +=(size_t i)
		{
			if (mStride == 0)
				mPtr += i;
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

			return *this;
		}

		template <typename T>
		inline constexpr sliced_array_proxy_const_iterator<T>::sliced_array_proxy_const_iterator(const sliced_array_proxy_iterator<T> &other) :
			mPtr(other.mPtr),
			mStride(other.mStride),
			mSegmentLeft(other.mSegmentLeft),
			mSegment(other.mSegment)
		{
		}

		template <typename T, typename OutIter>
		inline constexpr OutIter copy
		(
			sliced_array_proxy_const_iterator<T> begin,
			sliced_array_proxy_const_iterator<T> end,
			OutIter destination
		)
		{
			if ((begin.mStride == 0) and (end.mStride == 0))
				return copy(begin.mPtr, end.mPtr, destination);
			else
			{
				while (begin.mPtr < end.mPtr)
				{
					const auto dist = std::min(begin.mSegmentLeft, size_t(end.mPtr - begin.mPtr));

					destination = copy(begin.mPtr, begin.mPtr + dist, destination);
					begin += dist;
				}

				return destination;
			}
		}

		template <typename T, typename OutIter>
		inline constexpr OutIter copy
		(
			sliced_array_proxy_iterator<T> begin,
			sliced_array_proxy_iterator<T> end,
			OutIter destination
		)
		{
			return
				copy
				(
					sliced_array_proxy_const_iterator<T>(begin),
					sliced_array_proxy_const_iterator<T>(end),
					destination
				);
		}

		template <typename T>
		constexpr sliced_array_proxy_iterator<T> copy
		(
			const T *begin,
			const T *end,
			sliced_array_proxy_iterator<T> destination
		)
		{
			if (destination.mStride == 0)
				return sliced_array_proxy_iterator<T>(std::copy(begin, end, destination.mPtr), 0, 1, 1);
			else
			{
				while (begin != end)
				{
					const auto dist = std::min(destination.mSegmentLeft, size_t(end - begin));

					std::copy(begin, begin + dist, destination.mPtr);
					begin += dist;
					destination += dist;
				}

				return destination;
			}
		}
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
		auto distance = std::min<size_t>(mArray.end() - mSlice.begin(mArray.data()), mSlice.end_index() - mSlice.begin_index());

		ssize_t segmentLeft = (ssize_t)segment - (distance % segment + stride);

		if (segmentLeft <= 0)
		{
			distance += stride - segmentLeft;
			segmentLeft = segment;
		}

		return iterator(mArray.data() + distance, stride, segmentLeft, segment);
	}

	template <typename T>
	inline constexpr size_t sliced_array_proxy<T>::size() const
	{
		return mSlice.size();
	}
}

#endif
