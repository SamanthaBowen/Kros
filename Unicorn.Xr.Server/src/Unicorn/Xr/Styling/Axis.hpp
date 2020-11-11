#ifndef Unicorn_Xr_Styling_Axis_hpp
#define Unicorn_Xr_Styling_Axis_hpp

#include <cstdint>
#include <stdexcept>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

namespace Unicorn::Xr::Styling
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
		auto A(AxisValue axis, T &&obj) -> decltype(X(std::forward<T>(obj)))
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
	
	/*!
		\return Represents an axis.
	*/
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
			default:
				throw std::logic_error("Invalid Axis Value");
		}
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
			default:
				throw std::logic_error("Invalid Axis Value");
		}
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
			default:
				throw std::logic_error("Invalid Axis Value");
		}
	}
}

#endif
