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

#ifndef Kros_XrUi_Styling_Layout_SizeLengthComputed_hpp
#define Kros_XrUi_Styling_Layout_SizeLengthComputed_hpp

#include "SizeLengthContainerRatio.hpp"
#include "SizeLengthSemiresolved.hpp"

namespace Kros::XrUi::Styling
{
	enum class SizeLengthSpecOption
	{
		Unspecified,
		Inherit,
		Auto,
	};

	enum class SizeLengthComputedOption
	{
		Auto = std::underlying_type_t<SizeLengthSpecOption>(SizeLengthSpecOption::Auto)
	};

	class SizeLengthComputed;

	template <typename T>
	constexpr const T *get_if(const SizeLengthComputed *obj);

	template <typename T>
	constexpr T *get_if(SizeLengthComputed *obj);

	class SizeLengthComputed
	{
		template <typename T>
		friend constexpr const T *get_if(const SizeLengthComputed *obj);

		template <typename T>
		friend constexpr T *get_if(SizeLengthComputed *obj);

		public:
			static constexpr SizeLengthComputedOption Auto = SizeLengthComputedOption::Auto;
			static constexpr const Geometry::Length Zero = Geometry::Length::from_value(0);
			static constexpr const Geometry::Length Infinity = Geometry::Length::from_value(std::numeric_limits<double>::infinity());

			/* TODO: constexpr */ SizeLengthComputed(const SizeLengthComputed &other);
			constexpr SizeLengthComputed(SizeLengthComputedOption value);
			constexpr SizeLengthComputed(Geometry::Length value);
			constexpr SizeLengthComputed(SizeLengthContainerRatio value);

			constexpr bool operator ==(const SizeLengthComputed &rhs) const;
			constexpr bool operator !=(const SizeLengthComputed &rhs) const;

			size_t hash_code() const;

			constexpr SizeLengthSemiresolved Semiresolve(Geometry::Length automaticLength) const;

			constexpr Geometry::Length Resolve(Geometry::Length automaticLength, Geometry::Length containerLength, double containerTotalRatio) const;
			constexpr Geometry::Length Resolve(Geometry::Length automaticLength) const;
		private:
			std::variant
			<
				SizeLengthComputedOption,
				Geometry::Length,
				SizeLengthContainerRatio
			>
			mValue;
	};

	template <typename T>
	inline constexpr const T *get_if(const SizeLengthComputed *obj)
	{
		if (obj)
			return std::get_if<T>(&obj->mValue);
		else
			return nullptr;
	}

	template <typename T>
	inline constexpr T *get_if(SizeLengthComputed *obj)
	{
		if (obj)
			return std::get_if<T>(&obj->mValue);
		else
			return nullptr;
	}

	/*
	inline std::string to_string(const SizeLengthComputed &obj)
	{
		if (const auto *option = get_if<SizeLengthComputedOption>(&obj))
		{
			switch (*option)
			{
				case SizeLengthComputedOption::Auto:
					return "auto";
			}

			throw std::logic_error("Invalid Enum Value");
		}
		else if (const auto *length = get_if<Geometry::Length>(&obj))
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

	inline SizeLengthComputed::SizeLengthComputed(const SizeLengthComputed &other) :
		mValue(other.mValue)
	{
	}

	inline constexpr SizeLengthComputed::SizeLengthComputed(SizeLengthComputedOption value) :
		mValue(value)
	{
	}

	inline constexpr SizeLengthComputed::SizeLengthComputed(Geometry::Length value) :
		mValue(value)
	{
	}

	inline constexpr SizeLengthComputed::SizeLengthComputed(SizeLengthContainerRatio value) :
		mValue(value)
	{
	}

	inline constexpr bool SizeLengthComputed::operator ==(const SizeLengthComputed &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool SizeLengthComputed::operator !=(const SizeLengthComputed &rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline size_t SizeLengthComputed::hash_code() const
	{
		if (const auto *option = std::get_if<SizeLengthComputedOption>(&mValue))
			return std::hash<SizeLengthComputedOption>()(*option);
		else if (const auto *length = std::get_if<Geometry::Length>(&mValue))
			return std::hash<Geometry::Length::value_type>()(length->value());
		else if (const auto *ratio = std::get_if<SizeLengthContainerRatio>(&mValue))
			return ratio->hash_code();
		else
			throw std::bad_variant_access();
	}

	inline constexpr SizeLengthSemiresolved SizeLengthComputed::Semiresolve(Geometry::Length automaticLength) const
	{
		if (const auto *option = std::get_if<SizeLengthComputedOption>(&mValue))
		{
			switch (*option)
			{
				case SizeLengthComputedOption::Auto:
					return automaticLength;
			}

			throw std::logic_error("Invalid Size Length Computed Option Enum Value");
		}
		else if (const auto *length = std::get_if<Geometry::Length>(&mValue))
			return *length;
		else if (const auto *ratio = std::get_if<SizeLengthContainerRatio>(&mValue))
			return *ratio;
		else
			throw std::bad_variant_access();
	}

	inline constexpr Geometry::Length SizeLengthComputed::Resolve
	(
		Geometry::Length automaticLength, Geometry::Length containerLength, double containerTotalRatio
	) const
	{
		if (const auto *option = std::get_if<SizeLengthComputedOption>(&mValue))
		{
			switch (*option)
			{
				case SizeLengthComputedOption::Auto:
					return automaticLength;
			}

			throw std::logic_error("Invalid Size Length Computed Option Enum Value");
		}
		else if (const auto *length = std::get_if<Geometry::Length>(&mValue))
			return *length;
		else if (const auto *ratio = std::get_if<SizeLengthContainerRatio>(&mValue))
			return containerLength * (ratio->Value / containerTotalRatio);
		else
			throw std::bad_variant_access();
	}

	inline constexpr Geometry::Length SizeLengthComputed::Resolve(Geometry::Length automaticLength) const
	{
		if (const auto *option = std::get_if<SizeLengthComputedOption>(&mValue))
		{
			switch (*option)
			{
				case SizeLengthComputedOption::Auto:
					return automaticLength;
			}

			throw std::logic_error("Invalid Size Length Computed Option Enum Value");
		}
		else if (const auto *length = std::get_if<Geometry::Length>(&mValue))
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
	struct hash<Kros::XrUi::Styling::SizeLengthComputed>
	{
		inline constexpr size_t operator ()(const Kros::XrUi::Styling::SizeLengthComputed &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
