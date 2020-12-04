#ifndef Unicorn_Xr_Geometry_BoxThickness_hpp
#define Unicorn_Xr_Geometry_BoxThickness_hpp

#include <utility>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include "Quantities.hpp"

#include "Unicorn/Xr/Styling/BoxThickness.hpp"

namespace Unicorn::Xr::Geometry
{
	//! \brief Describes a thickness length for each side of a 3D box.
	struct BoxThickness
	{
		//! \brief The thickness of the negative and positive side of each axis.
		boost::qvm::vec<std::pair<Length, Length>, 3> Values;

		//! \brief Construct with zero thickness on each side.
		BoxThickness();

		BoxThickness(const Styling::BoxThickness &other);
		explicit BoxThickness(const boost::qvm::vec<std::pair<Length, Length>, 3> &values);
		
		BoxThickness &operator +=(const BoxThickness &rhs);
		BoxThickness operator +(const BoxThickness &rhs) const;
		
		//! \brief Get the offset of the center of a box caused by padding of this thickness.
		boost::qvm::vec<Length, 3> GetCenterDelta() const;

		//! \brief Get the difference of the size of a box caused by padding of this thickness.
		boost::qvm::vec<Length, 3> GetSizeDelta() const;
	};
	
	inline BoxThickness::BoxThickness() :
		BoxThickness
		(
			boost::qvm::vec<std::pair<Length, Length>, 3>
			{
				std::pair<Length, Length> { Length::from_value(0), Length::from_value(0) },
				std::pair<Length, Length> { Length::from_value(0), Length::from_value(0) },
				std::pair<Length, Length> { Length::from_value(0), Length::from_value(0) }
			}
		)
	{
	}
	
	inline BoxThickness::BoxThickness(const Styling::BoxThickness &other) :
		Values(other.Values)
	{
	}
	
	inline BoxThickness::BoxThickness(const boost::qvm::vec<std::pair<Length, Length>, 3> &values) :
		Values(values)
	{
	}
	
	inline BoxThickness &BoxThickness::operator +=(const BoxThickness &rhs)
	{
		X(Values).first += X(rhs.Values).first;
		X(Values).second += X(rhs.Values).second;
		Y(Values).first += Y(rhs.Values).first;
		Y(Values).second += Y(rhs.Values).second;
		Z(Values).first += Z(rhs.Values).first;
		Z(Values).second += Z(rhs.Values).second;
		
		return *this;
	}
	
	inline BoxThickness BoxThickness::operator +(const BoxThickness &rhs) const
	{
		return
			BoxThickness
			(
				boost::qvm::vec<std::pair<Length, Length>, 3>
				{
					std::pair<Length, Length> { X(Values).first + X(rhs.Values).first, X(Values).second + X(rhs.Values).second },
					std::pair<Length, Length> { Y(Values).first + Y(rhs.Values).first, Y(Values).second + Y(rhs.Values).second },
					std::pair<Length, Length> { Z(Values).first + Z(rhs.Values).first, Z(Values).second + Z(rhs.Values).second }
				}
			);
	}
	
	inline boost::qvm::vec<Length, 3> BoxThickness::GetCenterDelta() const
	{
		return
			{
				(X(Values).first - X(Values).second)/2,
				(Y(Values).first - Y(Values).second)/2,
				(Z(Values).first - Z(Values).second)/2
			};
	}
	
	inline boost::qvm::vec<Length, 3> BoxThickness::GetSizeDelta() const
	{
		return
			{
				X(Values).first + X(Values).second,
				Y(Values).first + Y(Values).second,
				Z(Values).first + Z(Values).second
			};
	}
}

#endif
