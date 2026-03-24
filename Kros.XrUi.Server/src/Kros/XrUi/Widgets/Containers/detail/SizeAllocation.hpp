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

#ifndef Kros_XrUi_Widgets_Containers_detail_SizeAllocation_hpp
#define Kros_XrUi_Widgets_Containers_detail_SizeAllocation_hpp

#include <algorithm>
#include "Kros/XrUi/Styling/Layout/SizeLengthSemiresolved.hpp"

namespace Kros::XrUi::Widgets::Containers::detail
{
	class TotalSizeAllocation;

	class MaxSizeAllocation
	{
		friend TotalSizeAllocation;

		public:
			constexpr MaxSizeAllocation();

			constexpr void Reset();
			constexpr void Accumulate(Styling::SizeLengthSemiresolved sizeLength);
			constexpr double GetContainerRatio(Geometry::Length containerSize) const;
		private:
			Geometry::Length mLength;
			double mRatio;
	};

	class TotalSizeAllocation
	{
		public:
			constexpr TotalSizeAllocation();

			constexpr void Reset();
			constexpr void Accumulate(Styling::SizeLengthSemiresolved sizeLength);
			constexpr double GetContainerRatio(Geometry::Length containerSize) const;
		private:
			Geometry::Length mLength;
			double mRatio;
	};

	inline constexpr MaxSizeAllocation::MaxSizeAllocation() :
		mLength(Geometry::Length::from_value(0)),
		mRatio(0)
	{
	}

	inline constexpr void MaxSizeAllocation::Reset()
	{
		mLength = Geometry::Length::from_value(0);
		mRatio = 0;
	}

	inline constexpr void MaxSizeAllocation::Accumulate(Styling::SizeLengthSemiresolved sizeLength)
	{
		if (const auto *length = Styling::get_if<Geometry::Length>(&sizeLength))
			mLength = std::max(mLength, *length);
		else if (const auto *ratio = Styling::get_if<Styling::SizeLengthContainerRatio>(&sizeLength))
			mRatio = std::max(mRatio, ratio->Value);
		else
			throw std::bad_variant_access();
	}

	inline constexpr double MaxSizeAllocation::GetContainerRatio(Geometry::Length containerSize) const
	{
		// HACK: std::max will probably return the first argument if the second one is NAN, but I'm not sure.
		return std::max(1.0, std::max<double>(mRatio, mLength / containerSize));
	}

	inline constexpr TotalSizeAllocation::TotalSizeAllocation() :
		mLength(Geometry::Length::from_value(0)),
		mRatio(0)
	{
	}

	inline constexpr void TotalSizeAllocation::Reset()
	{
		mLength = Geometry::Length::from_value(0);
		mRatio = 0;
	}

	inline constexpr void TotalSizeAllocation::Accumulate(Styling::SizeLengthSemiresolved sizeLength)
	{
		if (const auto *length = Styling::get_if<Geometry::Length>(&sizeLength))
			mLength = mLength + *length;
		else if (const auto *ratio = Styling::get_if<Styling::SizeLengthContainerRatio>(&sizeLength))
			mRatio = mRatio + ratio->Value;
		else
			throw std::bad_variant_access();
	}

	inline constexpr double TotalSizeAllocation::GetContainerRatio(Geometry::Length containerSize) const
	{
		// HACK: std::max will probably return the first argument if the second one is NAN, but I'm not sure.
		return std::max(1.0, mRatio / (1.0 - (mLength / containerSize)));
	}
}

namespace boost
{
	namespace qvm
	{
		template <>
		struct is_scalar<Kros::XrUi::Widgets::Containers::detail::MaxSizeAllocation> :
			public std::true_type
		{
		};
	}
}

#endif
