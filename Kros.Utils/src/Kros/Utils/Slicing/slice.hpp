#ifndef Kros_Utils_Slicing_slice_hpp
#define Kros_Utils_Slicing_slice_hpp

#include <algorithm>
#include <limits>

#include "Kros/Utils/array_proxy.hpp"
#include "Kros/Utils/Hash/hash.hpp"

namespace Kros::Utils
{
	template <typename T>
	class sliced_array_proxy;

	/*!
		\ingroup Kros_Cpp_Utils
		\brief Represents a way to slice a sequence of elements into a new sequence.
	*/
	class slice
	{
		public:
			//! \brief Construct a contiguous slice that includes every element at and after begin.
			constexpr slice(size_t begin);

			//! \brief Construct a contiguous slice that includes every element at and after begin but before end.
			constexpr slice(size_t begin, size_t end);

			/*!
				\brief Construct a slice with a begin, end, and stride.

				The slice includes elements at indexes in the range [begin, end), skipping every stride elements after begin.
				If stride is 0, then the slice will be contiguous
			*/
			constexpr slice(size_t begin, size_t end, size_t stride);

			/*!
				\brief Construct a slice with a begin, end, stride, and segment.

				The slice includes elements at indexes in the range [begin, end) in segments of segment size,
				skipping every stride elements in between segments.
				If stride is 0, then the slice will be contiguous and the segment argument will be ignored.
			*/
			constexpr slice(size_t begin, size_t end, size_t stride, size_t segment);

			size_t hash_code() const;

			//! \brief Get a proxy represented the sequence of elements made by slicing the given array using this slice.
			template <typename T>
			constexpr sliced_array_proxy<T> operator()(array_proxy<T> a) const;

			constexpr bool operator ==(const slice &rhs) const;
			constexpr bool operator !=(const slice &rhs) const;
			constexpr slice operator *(size_t rhs) const;
			constexpr slice operator /(size_t rhs) const;

			constexpr size_t begin_index() const;	//!< Get the index of the first element of the slice.
			constexpr size_t end_index() const;		//!< Get the index immediately after the last element of the slice.

			/*!
				\brief Get the number of elements in between each segment.

				Contiguous slices have a stride of 0.
			*/
			constexpr size_t stride() const;

			/*!
				\brief Get the number of elements within each segment.

				Contiguous slices have a segment size of 1.
			*/
			constexpr size_t segment() const;

			/*!
				\brief Get whether there are no gaps.

				This slice is contiguous if stride is 0.
			*/
			constexpr bool is_contiguous() const;

			constexpr size_t size() const;			//!< Get the total number of elements in the slice.

			constexpr bool is_divisible_by(size_t rhs) const;

			//! \brief Returns ptr.
			template <typename T>
			constexpr T *begin(T *ptr) const;

			//! \brief Returns an after-the-last-element pointer of the array pointed to by ptr.
			template <typename T>
			constexpr T *end(T *ptr) const;
		private:
			static constexpr size_t UnboundEnd = std::numeric_limits<size_t>::max();

			size_t mBegin;
			size_t mEnd;
			size_t mStride;
			size_t mSegment;
	};

	inline constexpr slice::slice(size_t begin) :
		slice(begin, std::numeric_limits<size_t>::max())
	{
	}
	
	inline constexpr slice::slice(size_t begin, size_t end) :
		slice(begin, end, 0)
	{
	}
	
	inline constexpr slice::slice(size_t begin, size_t end, size_t stride) :
		slice(begin, end, stride, 1)
	{
	}

	inline constexpr slice::slice(size_t begin, size_t end, size_t stride, size_t segment) :
		mBegin(begin),
		mEnd(end),
		mStride(stride),
		mSegment(segment)
	{
		if (mSegment == 0)
			throw std::invalid_argument("Segment must not be 0.");

		// If the end is not unbounded, then we can make some simplifications to the parameters.
		if (mEnd != UnboundEnd)
		{
			// If the end of a slice lands in a stride gap, we can move the end to the end of the last segment.
			if ((0 < mEnd) and (mEnd % (mSegment + mStride) == 0))
				mEnd -= mStride;
			else if (mSegment < mEnd % (mSegment + mStride))
				mEnd = (mEnd / (mSegment + mStride))*(mSegment + mStride) + mSegment;

			// If the end occurs before the first stride gap, then stride might as well be 0.
			if (mEnd - mBegin <= mSegment)
				mStride = 0;
		}

		// If there is no stride (i.e. it's contiguous), then it might as well be one segment per item.
		if (mStride == 0)
			mSegment = 1;
	}

	inline size_t slice::hash_code() const
	{
		return combined_hash(mBegin, mEnd, mStride, mSegment);
	}

	inline constexpr bool slice::operator ==(const slice &rhs) const
	{
		return
			(mBegin == rhs.mBegin) and
			(mEnd == rhs.mEnd) and
			(mStride == rhs.mStride) and
			(mSegment == rhs.mSegment);
	}

	inline constexpr bool slice::operator !=(const slice &rhs) const
	{
		return
			(mBegin != rhs.mBegin) or
			(mEnd != rhs.mEnd) or
			(mStride != rhs.mStride) or
			(mSegment != rhs.mSegment);
	}

	inline constexpr slice slice::operator *(size_t rhs) const
	{
		if (mEnd == UnboundEnd)
			return slice(mBegin * rhs, UnboundEnd, mStride * rhs, mSegment * rhs);
		else
			return slice(mBegin * rhs, mEnd * rhs, mStride * rhs, mSegment * rhs);
	}

	inline constexpr bool slice::is_divisible_by(size_t rhs) const
	{
		return
			mBegin % rhs == 0 and
			(mEnd == UnboundEnd or mEnd % rhs == 0) and
			mStride % rhs == 0 and
			(is_contiguous() or mSegment % rhs == 0);
	}

	inline constexpr slice slice::operator /(size_t rhs) const
	{
		if (mEnd == UnboundEnd)
			return slice(mBegin / rhs, UnboundEnd, mStride / rhs, mSegment * rhs);
		else
			return slice(mBegin / rhs, mEnd / rhs, mStride / rhs, is_contiguous() ? 1 : mSegment / rhs);
	}

	inline constexpr size_t slice::begin_index() const
	{
		return mBegin;
	}

	template <typename T>
	inline constexpr T *slice::begin(T *ptr) const
	{
		return ptr + mBegin;
	}

	inline constexpr size_t slice::end_index() const
	{
		return mEnd;
	}

	template <typename T>
	inline constexpr T *slice::end(T *ptr) const
	{
		if (mEnd == UnboundEnd)
			return (T *)(UnboundEnd);
		else
			return ptr + mEnd;
	}

	inline constexpr size_t slice::stride() const
	{
		return mStride;
	}

	inline constexpr size_t slice::segment() const
	{
		return mSegment;
	}

	inline constexpr bool slice::is_contiguous() const
	{
		return mStride == 0;
	}

	inline constexpr size_t slice::size() const
	{
		const auto unslicedLength = mEnd - mBegin;

		const auto stridedSegments = unslicedLength / (mSegment + mStride);
		const auto excess = std::min(unslicedLength % (mSegment + mStride), mSegment);

		return (stridedSegments * mSegment) + excess;
	}
}

#include "sliced_array_proxy.hpp"

namespace Kros::Utils
{
	template <typename T>
	inline constexpr sliced_array_proxy<T> slice::operator()(array_proxy<T> a) const
	{
		return sliced_array_proxy<T>(a, *this);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Utils::slice>
	{
		constexpr size_t operator()(const Kros::Utils::slice &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
