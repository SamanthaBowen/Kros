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

// HACK: Avoid include problems.
#include "StructFormat.hpp"

#ifndef Kros_XrUi_Scenes_Elements_ElementFormat_hpp
#define Kros_XrUi_Scenes_Elements_ElementFormat_hpp

#include <type_traits>
#include <variant>
#include <Kros/Utils/Math/Functions.hpp>
#include <Kros/Aux/Media/Video/PixelImageEncoding.hpp>

#include "ScalarFormat.hpp"

namespace Kros::XrUi::Scenes
{
	class ElementFormat;

	class ElementFormat :
		public std::variant<ScalarFormat, StructFormat>
	{
		public:
			ElementFormat(ScalarFormat value);
			ElementFormat(ScalarFormatInfo value);
			ElementFormat(const StructFormat& value);
			ElementFormat(StructFormat&& value);

			ElementFormat(Aux::Media::Video::PixelImageEncoding encoding);

			explicit operator Aux::Media::Video::PixelImageEncoding() const;

			bool operator ==(ElementFormat rhs) const;
			bool operator !=(ElementFormat rhs) const;

			size_t GetSizeInBits() const;
			size_t GetMinimumSizeInBytes() const;
			std::optional<size_t> TryGetSizeInBytes() const;
	};

	template <typename T>
	const T* get_if(const ElementFormat* obj)
	{
		return std::get_if<T>(obj);
	}

	template <typename T>
	T* get_if(ElementFormat* obj)
	{
		return std::get_if<T>(obj);
	}

	template <typename T>
	const T& get(const ElementFormat& obj)
	{
		return std::get<T>(obj);
	}

	template <typename T>
	T& get(ElementFormat& obj)
	{
		return std::get<T>(obj);
	}

	inline ElementFormat::ElementFormat(ScalarFormat value) :
		std::variant<ScalarFormat, StructFormat>(value)
	{
	}

	inline ElementFormat::ElementFormat(ScalarFormatInfo value) :
		ElementFormat(ScalarFormat(value))
	{
	}

	inline ElementFormat::ElementFormat(const StructFormat& value) :
		std::variant<ScalarFormat, StructFormat>(value)
	{
	}

	inline ElementFormat::ElementFormat(StructFormat&& value) :
		std::variant<ScalarFormat, StructFormat>(std::move(value))
	{
	}

	inline ElementFormat::ElementFormat(Aux::Media::Video::PixelImageEncoding encoding) :
		ElementFormat(StructFormat(encoding))
	{
	}

	inline bool ElementFormat::operator ==(ElementFormat rhs) const
	{
		return (const std::variant<ScalarFormat, StructFormat>&)(*this) == (const std::variant<ScalarFormat, StructFormat>&)(rhs);
	}

	inline bool ElementFormat::operator !=(ElementFormat rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t ElementFormat::GetSizeInBits() const
	{
		return
			std::visit
			(
				[](const auto& v) -> size_t
				{
					if constexpr (std::is_same_v<std::decay_t<decltype(v)>, ScalarFormat>)
						return ScalarFormatInfo(v).GetSizeInBits();
					else
						return v.GetSizeInBits();
				},
				(const std::variant<ScalarFormat, StructFormat>&)(*this)
			);
	}

	inline size_t ElementFormat::GetMinimumSizeInBytes() const
	{
		return Utils::Math::divide_round_away_from_zero(GetSizeInBits(), 8);
	}

	inline std::optional<size_t> ElementFormat::TryGetSizeInBytes() const
	{
		return Utils::Math::try_divide_evenly(GetSizeInBits(), 8);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::ElementFormat>
	{
		size_t operator ()(const Kros::XrUi::Scenes::ElementFormat& obj) const
		{
			return
				hash
				<
					std::variant<Kros::XrUi::Scenes::ScalarFormat, Kros::XrUi::Scenes::StructFormat>
				>()
				(obj);
		}
	};
}

#endif
