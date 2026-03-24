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

#ifndef Kros_Aux_Graphics_Colors_detail_color_model_traits_hpp
#define Kros_Aux_Graphics_Colors_detail_color_model_traits_hpp

#include "../CieXYZ.hpp"
#include "../Rgb.hpp"

namespace Kros::Aux::Graphics::Colors::detail
{
	template <typename T>
	struct color_model_traits;

	template <>
	struct color_model_traits<CieXYZ>
	{
		using channel_type = CieXYZ::channel_type;

		using with_alpha = CieXYZa;
		using without_alpha = CieXYZ;
	};

	template <>
	struct color_model_traits<CieXYZa>
	{
		using channel_type = CieXYZa::channel_type;

		using with_alpha = CieXYZa;
		using without_alpha = CieXYZ;
	};

	template <typename U>
	struct color_model_traits<Rgb<U>>
	{
		using channel_type = typename Rgb<U>::channel_type;

		using with_alpha = Rgba<U>;
		using without_alpha = Rgb<U>;
	};

	template <typename U>
	struct color_model_traits<Rgba<U>>
	{
		using channel_type = typename Rgba<U>::channel_type;

		using with_alpha = Rgba<U>;
		using without_alpha = Rgb<U>;
	};

	template <typename U>
	struct color_model_traits<Bgr<U>>
	{
		using channel_type = typename Bgr<U>::channel_type;

		using with_alpha = Bgra<U>;
		using without_alpha = Bgr<U>;
	};

	template <typename U>
	struct color_model_traits<Bgra<U>>
	{
		using channel_type = typename Bgra<U>::channel_type;

		using with_alpha = Bgra<U>;
		using without_alpha = Bgr<U>;
	};
}

#endif
