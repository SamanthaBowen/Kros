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

#ifndef Kros_XrUi_Styling_Layout_SizeLengthSpec_hpp
#define Kros_XrUi_Styling_Layout_SizeLengthSpec_hpp

namespace Kros::XrUi::Styling
{
	class SizeLengthSpec;

	template <typename T>
	constexpr const T *get_if(const SizeLengthSpec *obj);

	class SizeLengthSpec
	{
		template <typename T>
		friend constexpr const T *Styling::get_if(const SizeLengthSpec *obj);

		public:
			static constexpr const SizeLengthSpecOption Unspecified = SizeLengthSpecOption::Unspecified;
			static constexpr const SizeLengthSpecOption Inherit = SizeLengthSpecOption::Inherit;
			static constexpr const SizeLengthSpecOption Auto = SizeLengthSpecOption::Auto;
			static constexpr const Geometry::Length Zero = Geometry::Length::from_value(0);
			static constexpr const Geometry::Length Infinity = Geometry::Length::from_value(std::numeric_limits<double>::infinity());

			constexpr SizeLengthSpec(SizeLengthSpecOption value);
			constexpr SizeLengthSpec(Geometry::Length value);
			constexpr SizeLengthSpec(SizeLengthContainerRatio value);

			constexpr bool operator ==(const SizeLengthSpec &rhs) const;
			constexpr bool operator !=(const SizeLengthSpec &rhs) const;

			constexpr bool GetIsFullySpecified() const;
			constexpr SizeLengthSpec GetCascaded(SizeLengthSpec upper) const;
			constexpr void Cascade(SizeLengthSpec upper);
			SizeLengthComputed Compute(const SizeLengthComputed *parent) const;
		private:
			std::variant
			<
				SizeLengthSpecOption,
				Geometry::Length,
				SizeLengthContainerRatio
			>
			mValue;
	};

	template <typename T>
	inline constexpr const T *get_if(const SizeLengthSpec *obj)
	{
		return std::get_if<T>(&obj->mValue);
	}

	inline constexpr SizeLengthSpec::SizeLengthSpec(SizeLengthSpecOption value) :
		mValue(value)
	{
	}

	inline constexpr SizeLengthSpec::SizeLengthSpec(Geometry::Length value) :
		mValue(value)
	{
	}

	inline constexpr SizeLengthSpec::SizeLengthSpec(SizeLengthContainerRatio value) :
		mValue(value)
	{
	}

	inline constexpr bool SizeLengthSpec::operator ==(const SizeLengthSpec &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool SizeLengthSpec::operator !=(const SizeLengthSpec &rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr bool SizeLengthSpec::GetIsFullySpecified() const
	{
		if (const auto *option = std::get_if<SizeLengthSpecOption>(&mValue))
		{
			switch (*option)
			{
				case Unspecified:
				case Inherit:
					return false;
				case Auto:
					return true;
			}
		}
		else if (std::get_if<Geometry::Length>(&mValue))
			return true;
		else if (std::get_if<SizeLengthContainerRatio>(&mValue))
			return true;
		else
			throw std::bad_variant_access();
	}

	inline constexpr SizeLengthSpec SizeLengthSpec::GetCascaded(SizeLengthSpec upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}

	inline constexpr void SizeLengthSpec::Cascade(SizeLengthSpec upper)
	{
		if (*this == Unspecified)
			*this = upper;
	}
}

#endif
