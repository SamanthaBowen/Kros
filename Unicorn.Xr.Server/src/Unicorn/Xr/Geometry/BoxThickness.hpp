#ifndef Unicorn_Xr_Geometry_BoxThickness_hpp
#define Unicorn_Xr_Geometry_BoxThickness_hpp

#include <utility>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include "Quantities.hpp"

namespace Unicorn::Xr::Geometry
{
	struct BoxThickness
	{
		boost::qvm::vec<std::pair<Length, Length>, 3> Values;

		BoxThickness();
		explicit BoxThickness(const boost::qvm::vec<std::pair<Length, Length>, 3> &values);
		
		boost::qvm::vec<Length, 3> GetCenterDelta() const;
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
	
	inline BoxThickness::BoxThickness(const boost::qvm::vec<std::pair<Length, Length>, 3> &values) :
		Values(values)
	{
	}
	
	inline boost::qvm::vec<Length, 3> BoxThickness::GetCenterDelta() const
	{
		return
			{
				X(Values).first - X(Values).second,
				Y(Values).first - Y(Values).second,
				Z(Values).first - Z(Values).second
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
