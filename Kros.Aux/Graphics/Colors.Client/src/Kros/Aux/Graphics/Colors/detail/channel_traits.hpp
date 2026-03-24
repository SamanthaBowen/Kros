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

#ifndef Kros_Aux_Graphics_Colors_detail_channel_traits_hpp
#define Kros_Aux_Graphics_Colors_detail_channel_traits_hpp

#include <type_traits>
#include <limits>

namespace Kros::Aux::Graphics::Colors::detail
{
	struct one
	{
		constexpr one() {}

		constexpr operator double() const { return 1.0; }
	};

	template <typename T, typename Enabled = void>
	struct channel_traits;

	template <>
	struct channel_traits<one, void>
	{
		static constexpr one max() { return one(); }

		template <typename U>
		static constexpr U to(one src)
		{
			return channel_traits<U>::max;
		}
	};

	template <>
	struct channel_traits<const one, void>
	{
		static constexpr one max() { return one(); }

		template <typename U>
		static constexpr U to(one src)
		{
			return channel_traits<U>::max;
		}
	};

	template <typename T>
	struct channel_traits<T, std::enable_if_t<std::is_integral_v<T>>>
	{
		static constexpr T min() { return 0; }
		static constexpr T max() { return std::numeric_limits<T>::max(); }

		template <typename U>
		static constexpr U to(T src)
		{
			return U(channel_traits<U>::max() * double(src) / max());
		}

		template <typename U>
		static constexpr T from(U src)
		{
			return T(max() * double(src) / channel_traits<U>::max());
		}
	};

	template <typename T>
	struct channel_traits<T, std::enable_if_t<std::is_floating_point_v<T>>>
	{
		static constexpr T min() { return 0.0; }
		static constexpr T max() { return 1.0; }

		template <typename U>
		static constexpr U to(T src)
		{
			return U(channel_traits<U>::max() * src);
		}

		template <typename U>
		static constexpr T from(U src)
		{
			return T(src) / channel_traits<U>::max();
		}
	};
}

#endif
