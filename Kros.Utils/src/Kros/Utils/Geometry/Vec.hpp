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

#ifndef Kros_Utils_Geometry_Vec_hpp
#define Kros_Utils_Geometry_Vec_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_operations.hpp>

#include "BoostExtension/qvm_units.hpp"

namespace Kros::Utils::Geometry
{
	template <typename T, int Dimensions>
	struct Vec : std::array<T, Dimensions>
	{
		inline constexpr Vec() = default;
		inline constexpr Vec(const Vec&) = default;
		inline constexpr Vec(Vec&&) = default;

		inline constexpr Vec(boost::qvm::vec<T, Dimensions> other) :
			std::array<T, Dimensions>(std::to_array(other.a))
		{
		}

		inline constexpr explicit Vec(std::array<T, Dimensions> other) :
			std::array<T, Dimensions>(std::move(other))
		{
		}

		template
		<
			typename... U,
			typename EnabledIf = std::enable_if_t<(std::is_convertible_v<U, T> && ...)>
		>
		inline constexpr Vec(U... elements) :
			std::array<T, Dimensions> { elements... }
		{
		}

		inline constexpr Vec& operator =(const Vec&) = default;
		inline constexpr Vec& operator =(Vec&&) = default;

		inline constexpr operator boost::qvm::vec<T, Dimensions>() const
		{
			return boost::qvm::convert_to<boost::qvm::vec<T, Dimensions>>(*this);
		}

		inline constexpr T& X() { return std::get<0>(*this); }
		inline constexpr const T& X() const { return std::get<0>(*this); }
		inline constexpr T& Y() { return std::get<1>(*this); }
		inline constexpr const T& Y() const { return std::get<1>(*this); }
		inline constexpr T& Z() { return std::get<2>(*this); }
		inline constexpr const T& Z() const { return std::get<2>(*this); }
		inline constexpr T& W() { return std::get<3>(*this); }
		inline constexpr const T& W() const { return std::get<3>(*this); }
	};

	template <typename T>
	using Vec2 = Vec<T, 2>;

	template <typename T>
	using Vec3 = Vec<T, 3>;

	template <typename T>
	using Vec4 = Vec<T, 4>;

	template <typename T, int Dimensions>
	inline constexpr T& X(Vec<T, Dimensions>& vector) { return std::get<0>(vector); }
	template <typename T, int Dimensions>
	inline constexpr const T& X(const Vec<T, Dimensions>& vector) { return std::get<0>(vector); }

	template <typename T, int Dimensions>
	inline constexpr T& Y(Vec<T, Dimensions>& vector) { return std::get<1>(vector); }
	template <typename T, int Dimensions>
	inline constexpr const T& Y(const Vec<T, Dimensions>& vector) { return std::get<1>(vector); }

	template <typename T, int Dimensions>
	inline constexpr T& Z(Vec<T, Dimensions>& vector) { return std::get<2>(vector); }
	template <typename T, int Dimensions>
	inline constexpr const T& Z(const Vec<T, Dimensions>& vector) { return std::get<2>(vector); }

	template <typename T, int Dimensions>
	inline constexpr T& W(Vec<T, Dimensions>& vector) { return std::get<3>(vector); }
	template <typename T, int Dimensions>
	inline constexpr const T& W(const Vec<T, Dimensions>& vector) { return std::get<3>(vector); }
}

namespace boost::qvm
{
	template <typename T, int Dimensions>
	struct is_vec<Kros::Utils::Geometry::Vec<T, Dimensions>> :
		std::true_type
	{
	};

	template <typename T, int Dimensions>
	struct vec_traits<Kros::Utils::Geometry::Vec<T, Dimensions>>
	{
		static constexpr int dim = Dimensions;

		using scalar_type = T;

		template <int I>
		inline static constexpr T read_element(const Kros::Utils::Geometry::Vec<T, Dimensions>& v)
		{
			return std::get<I>(v);
		}

		inline static constexpr T read_element_idx(int i, const Kros::Utils::Geometry::Vec<T, Dimensions>& v)
		{
			return v[i];
		}

		template <int I>
		inline static constexpr T& write_element(Kros::Utils::Geometry::Vec<T, Dimensions>& v)
		{
			return std::get<I>(v);
		}

		inline static constexpr T& write_element_idx(int i, Kros::Utils::Geometry::Vec<T, Dimensions>& v)
		{
			return v[i];
		}
	};
}

#endif
