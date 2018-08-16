#ifndef Unicorn_Xr_Graphics_Picture_hpp
#define Unicorn_Xr_Graphics_Picture_hpp

#include <memory>

#include <boost/qvm/vec.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

namespace Unicorn::Xr::Graphics
{
	class RasterPicture;

	class Picture
	{
		protected:
			using Density = decltype(1.0 / std::declval<boost::units::quantity<boost::units::si::length>>());
		public:
			virtual ~Picture() = default;

			virtual boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 2> GetPhysicalSize() const = 0;
			virtual std::shared_ptr<RasterPicture> Rasterize(Density minimumPixelDensity) const = 0;
	};
}

#include "RasterPicture.hpp"

#endif
