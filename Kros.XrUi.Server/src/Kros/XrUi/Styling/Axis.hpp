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

#ifndef Kros_XrUi_Styling_Axis_hpp
#define Kros_XrUi_Styling_Axis_hpp

#include <cstdint>
#include <stdexcept>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

namespace Kros::XrUi::Styling
{
	namespace detail
	{
		enum class AxisValue :
			uint8_t
		{
			X	= 0,
			Y	= 1,
			Z	= 2,
		};
		
		template <typename T>
		auto A(AxisValue axis, T&& obj) -> decltype(X(std::forward<T>(obj)))
		{
			switch (axis)
			{
				case AxisValue::X:
					return X(std::forward<T>(obj));
				case AxisValue::Y:
					return Y(std::forward<T>(obj));
				case AxisValue::Z:
					return Z(std::forward<T>(obj));
			}
		}
	}
	
	//! \brief Represents an axis.
	class Axis
	{
		public:
			static const Axis X;	//!< The physical/visual X axis.
			static const Axis Y;	//!< The physical/visual Y axis.
			static const Axis Z;	//!< The physical/visual Z axis.
			
			template <typename T>
			auto operator ()(T &&obj) const -> decltype(detail::A(std::declval<detail::AxisValue>(), std::forward<T>(obj)))
			{
				return detail::A(mValue, std::forward<T>(obj));
			}
			
			constexpr operator uint8_t() const;

			constexpr Axis GetComplimentaryAxis() const;
			boost::qvm::vec<double, 3> GetPositiveUnitVec() const;
			boost::qvm::vec<bool, 3> GetMaskVec() const;
		private:
			detail::AxisValue mValue;
			
			constexpr Axis(detail::AxisValue value);
	};
	
	inline constexpr Axis::Axis(detail::AxisValue value) :
		mValue(value)
	{
	}
	
	inline constexpr const Axis Axis::X(detail::AxisValue::X);
	inline constexpr const Axis Axis::Y(detail::AxisValue::Y);
	inline constexpr const Axis Axis::Z(detail::AxisValue::Z);
	
	inline constexpr Axis::operator uint8_t() const
	{
		return uint8_t(mValue);
	}

	inline constexpr Axis Axis::GetComplimentaryAxis() const
	{
		switch (*this)
		{
			case X:
				return Y;
			case Y:
				return X;
			case Z:
				throw std::invalid_argument("Z does not have a complimentary axis.");
		}

		throw std::logic_error("Invalid Axis Value");
	}
	
	inline boost::qvm::vec<double, 3> Axis::GetPositiveUnitVec() const
	{
		switch (*this)
		{
			case X:
				return boost::qvm::vec<double, 3> { 1, 0, 0 };
			case Y:
				return boost::qvm::vec<double, 3> { 0, 1, 0 };
			case Z:
				return boost::qvm::vec<double, 3> { 0, 0, 1 };
		}

		throw std::logic_error("Invalid Axis Value");
	}
	
	inline boost::qvm::vec<bool, 3> Axis::GetMaskVec() const
	{
		switch (*this)
		{
			case Axis::X:
				return {true, false, false};
			case Axis::Y:
				return {false, true, false};
			case Axis::Z:
				return {false, false, true};
		}

		throw std::logic_error("Invalid Axis Value");
	}
}

#endif
