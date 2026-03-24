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

#ifndef Kros_XrUi_Styling_Layout_SizeLengthSemiresolved_hpp
#define Kros_XrUi_Styling_Layout_SizeLengthSemiresolved_hpp

#include <variant>
#include "SizeLengthContainerRatio.hpp"

namespace Kros::XrUi::Styling
{
	class SizeLengthSemiresolved;

	template <typename L>
	constexpr SizeLengthSemiresolved operator *(L lhs, SizeLengthSemiresolved rhs);

	template <typename T>
	constexpr const T *get_if(const SizeLengthSemiresolved *obj);

	template <typename T>
	constexpr T *get_if(SizeLengthSemiresolved *obj);

	class SizeLengthSemiresolved
	{
		template <typename T>
		friend constexpr const T *get_if(const SizeLengthSemiresolved *obj);

		template <typename T>
		friend constexpr T *get_if(SizeLengthSemiresolved *obj);

		public:
			static constexpr const Geometry::Length Zero = Geometry::Length::from_value(0);
			static constexpr const Geometry::Length Infinity = Geometry::Length::from_value(std::numeric_limits<double>::infinity());

			/* TODO: constexpr */ SizeLengthSemiresolved(const SizeLengthSemiresolved &other);
			constexpr SizeLengthSemiresolved(Geometry::Length value);
			constexpr SizeLengthSemiresolved(SizeLengthContainerRatio value);

			constexpr bool operator ==(const SizeLengthSemiresolved &rhs) const;
			constexpr bool operator !=(const SizeLengthSemiresolved &rhs) const;

			size_t hash_code() const;

			constexpr Geometry::Length Resolve(Geometry::Length containerLength, double containerTotalRatio = 1) const;
			constexpr Geometry::Length Resolve() const;
		private:
			std::variant
			<
				Geometry::Length,
				SizeLengthContainerRatio
			>
			mValue;
	};

	template <typename T>
	inline constexpr const T *get_if(const SizeLengthSemiresolved *obj)
	{
		if (obj)
			return std::get_if<T>(&obj->mValue);
		else
			return nullptr;
	}

	template <typename T>
	inline constexpr T *get_if(SizeLengthSemiresolved *obj)
	{
		if (obj)
			return std::get_if<T>(&obj->mValue);
		else
			return nullptr;
	}

	/*
	inline std::string to_string(const SizeLengthSemiresolved &obj)
	{
		if (const auto *length = get_if<Geometry::Length>(&obj))
		{
			// TODO: Measurement printing
			return std::to_string(length->value()) + "m";
		}
		else if (const auto *ratio = get_if<SizeLengthContainerRatio>(&obj))
			return "ratio(" + std::to_string(ratio->Value) + ")";
		else
			throw std::bad_variant_access();
	}
	*/

	template <typename L>
	inline constexpr SizeLengthSemiresolved operator *(L lhs, SizeLengthSemiresolved rhs)
	{
		if (const auto *length = get_if<Geometry::Length>(&rhs))
			return lhs * *length;
		else if (const auto *ratio = get_if<SizeLengthContainerRatio>(&rhs))
			return lhs * *ratio;
		else
			throw std::bad_variant_access();
	}

	inline SizeLengthSemiresolved::SizeLengthSemiresolved(const SizeLengthSemiresolved &other) :
		mValue(other.mValue)
	{
	}

	inline constexpr SizeLengthSemiresolved::SizeLengthSemiresolved(Geometry::Length value) :
		mValue(value)
	{
	}

	inline constexpr SizeLengthSemiresolved::SizeLengthSemiresolved(SizeLengthContainerRatio value) :
		mValue(value)
	{
	}

	inline constexpr bool SizeLengthSemiresolved::operator ==(const SizeLengthSemiresolved &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool SizeLengthSemiresolved::operator !=(const SizeLengthSemiresolved &rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline size_t SizeLengthSemiresolved::hash_code() const
	{
		if (const auto *length = std::get_if<Geometry::Length>(&mValue))
			return std::hash<Geometry::Length::value_type>()(length->value());
		else if (const auto *ratio = std::get_if<SizeLengthContainerRatio>(&mValue))
			return ratio->hash_code();
		else
			throw std::bad_variant_access();
	}

	inline constexpr Geometry::Length SizeLengthSemiresolved::Resolve
	(
		Geometry::Length containerLength, double containerTotalRatio
	) const
	{
		if (const auto *length = std::get_if<Geometry::Length>(&mValue))
			return *length;
		else if (const auto *ratio = std::get_if<SizeLengthContainerRatio>(&mValue))
			return containerLength * (ratio->Value / containerTotalRatio);
		else
			throw std::bad_variant_access();
	}

	inline constexpr Geometry::Length SizeLengthSemiresolved::Resolve() const
	{
		if (const auto *length = std::get_if<Geometry::Length>(&mValue))
			return *length;
		else if (const auto *ratio = std::get_if<SizeLengthContainerRatio>(&mValue))
			throw std::logic_error("Container Ratio Size Length requires container size to resolve.");
		else
			throw std::bad_variant_access();
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::SizeLengthSemiresolved>
	{
		inline constexpr size_t operator ()(const Kros::XrUi::Styling::SizeLengthSemiresolved &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
