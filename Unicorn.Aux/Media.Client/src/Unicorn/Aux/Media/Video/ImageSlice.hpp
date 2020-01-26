#ifndef Unicorn_Aux_Media_Video_ImageSlice_hpp
#define Unicorn_Aux_Media_Video_ImageSlice_hpp

#include <Unicorn/Utils/Hash/hash.hpp>

namespace Unicorn::Aux::Media::Video
{
	struct ImageSlice
	{
		constexpr static ImageSlice GetBox(size_t beginX, size_t beginY, size_t width, size_t height, size_t totalWidth);

		size_t Begin;
		size_t SegmentSize;
		size_t Skip;
		size_t End;

		constexpr ImageSlice(size_t begin, size_t end);
		constexpr ImageSlice(size_t begin, size_t segmentSize, size_t skip, size_t end);

		constexpr bool operator ==(const ImageSlice &rhs) const;
		constexpr bool operator !=(const ImageSlice &rhs) const;

		constexpr bool GetIsContiguous() const;
	};

	inline constexpr ImageSlice ImageSlice::GetBox(size_t beginX, size_t beginY, size_t width, size_t height, size_t totalWidth)
	{
		return
			{
				beginX + totalWidth*beginY,
				width,
				totalWidth - width,
				(beginX + totalWidth*beginY) + (totalWidth*height)
			};
	}

	inline constexpr ImageSlice::ImageSlice(size_t begin, size_t segmentSize, size_t skip, size_t end) :
		Begin(begin),
		SegmentSize(segmentSize),
		Skip(skip),
		End(end)
	{
		if (end - begin < segmentSize)
		{
			SegmentSize = end - begin;
			Skip = 0;
		}
		
		if (end - begin <= segmentSize + Skip)
		{
			End = begin + segmentSize;
			Skip = 0;
		}
		
		// TODO: Reduce if End is within a Skipped portion.
	}

	inline constexpr ImageSlice::ImageSlice(size_t begin, size_t end) :
		Begin(begin),
		SegmentSize(end - begin),
		Skip(0),
		End(end)
	{
	}

	constexpr bool ImageSlice::operator ==(const ImageSlice &rhs) const
	{
		return
			Begin == rhs.Begin and
			SegmentSize == rhs.SegmentSize and
			Skip == rhs.Skip and
			End == rhs.End;
	}

	constexpr bool ImageSlice::operator !=(const ImageSlice &rhs) const
	{
		return
			Begin != rhs.Begin or
			SegmentSize != rhs.SegmentSize or
			Skip != rhs.Skip or
			End != rhs.End;
	}

	inline constexpr bool ImageSlice::GetIsContiguous() const
	{
		return SegmentSize == End - Begin;
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Media::Video::ImageSlice>
	{
		inline size_t operator ()(const Unicorn::Aux::Media::Video::ImageSlice &obj)
		{
			return
				Unicorn::Utils::combined_hash
				(
					obj.Begin,
					obj.SegmentSize,
					obj.Skip,
					obj.End
				);
		}
	};
}

#endif
