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

#ifndef Kros_XrUi_Styling_Direction_hpp
#define Kros_XrUi_Styling_Direction_hpp

#include <boost/qvm/vec.hpp>

#include "Axis.hpp"
#include "LinearDirection.hpp"

namespace Kros::XrUi::Styling
{
	namespace detail
	{
		template <typename T>
		class scalar_proxy
		{
			friend class Flow;

			public:
				constexpr operator T() const;
				constexpr scalar_proxy &operator =(T rhs);
			private:
				double mFactor;
				T &mReference;

				scalar_proxy() = delete;
				constexpr scalar_proxy(const scalar_proxy &) = default;
				constexpr scalar_proxy(scalar_proxy &&) = default;

				constexpr scalar_proxy(double factor, T &reference);
		};
		
		template <typename T>
		static constexpr scalar_proxy<T> make_proxy(double factor, T &reference);

		template <typename T>
		static constexpr T make_proxy(double factor, T reference);
	}
	
	//! \brief Represents an axis-aligned physical direction.
	struct Direction
	{
		static const Direction Left;
		static const Direction Right;
		static const Direction Down;
		static const Direction Up;
		static const Direction Back;
		static const Direction Front;
		
		Axis Axis;
		LinearDirection LinearDirection;
		
		template <typename V>
		auto dot(const V &vec) const -> decltype(detail::make_proxy(1.0, X(vec)));

		template <typename V>
		auto dot(V &vec) const -> decltype(detail::make_proxy(1.0, X(vec)));
		
		boost::qvm::vec<double, 3> GetUnitVec() const;
	};
	
	constexpr const Direction Direction::Left	{ Axis::X, LinearDirection::Negative };
	constexpr const Direction Direction::Right	{ Axis::X, LinearDirection::Positive };
	constexpr const Direction Direction::Down	{ Axis::Y, LinearDirection::Negative };
	constexpr const Direction Direction::Up		{ Axis::Y, LinearDirection::Positive };
	constexpr const Direction Direction::Back	{ Axis::Z, LinearDirection::Negative };
	constexpr const Direction Direction::Front	{ Axis::Z, LinearDirection::Positive };
	
	template <typename T>
	inline constexpr detail::scalar_proxy<T> detail::make_proxy(double factor, T &reference)
	{
		return scalar_proxy<T>(factor, reference);
	}

	template <typename T>
	inline constexpr T detail::make_proxy(double factor, T reference)
	{
		return factor * reference;
	}
	
	template <typename V>
	inline auto Direction::dot(const V &vec) const -> decltype(detail::make_proxy(1.0, X(vec)))
	{
		switch (Axis)
		{
			case Axis::X:
				return detail::make_proxy(int8_t(LinearDirection), X(vec));
			case Axis::Y:
				return detail::make_proxy(int8_t(LinearDirection), Y(vec));
			case Axis::Z:
				return detail::make_proxy(int8_t(LinearDirection), Z(vec));
			default:
				throw std::logic_error("Invalid Value");
		}
	}

	template <typename V>
	inline auto Direction::dot(V &vec) const -> decltype(detail::make_proxy(1.0, X(vec)))
	{
		switch (Axis)
		{
			case Axis::X:
				return detail::make_proxy(int8_t(LinearDirection), X(vec));
			case Axis::Y:
				return detail::make_proxy(int8_t(LinearDirection), Y(vec));
			case Axis::Z:
				return detail::make_proxy(int8_t(LinearDirection), Z(vec));
			default:
				throw std::logic_error("Invalid Value");
		}
	}
	
	inline boost::qvm::vec<double, 3> Direction::GetUnitVec() const
	{
		switch (Axis)
		{
			case Axis::X:
				return boost::qvm::vec<double, 3> { double(LinearDirection), 0, 0 };
			case Axis::Y:
				return boost::qvm::vec<double, 3> { 0, double(LinearDirection), 0 };
			case Axis::Z:
				return boost::qvm::vec<double, 3> { 0, 0, double(LinearDirection) };
			default:
				throw std::logic_error("Invalid Value");
		}
	}
}

#endif
