#ifndef Unicorn_Xr_Graphics_Picture_hpp
#define Unicorn_Xr_Graphics_Picture_hpp

#include <memory>
#include <optional>

#include <boost/qvm/vec.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

namespace Unicorn::Xr::Graphics
{
	class RasterPicture;

	/*!
		\brief Base class of pictures that are either rasterized, or can be rasterized.
	*/
	class Picture
	{
		protected:
			using Length = boost::units::quantity<boost::units::si::length>;
			using Density = decltype(1.0 / std::declval<Length>());
		public:
			virtual ~Picture() = default;

			virtual std::optional<boost::qvm::vec<Length, 2>> GetPhysicalSize() const = 0;

			/*!
				\brief Generate a rasterized picture at at least the given pixel density.
			*/
			virtual std::shared_ptr<RasterPicture> Rasterize(Density minimumPixelDensity) const = 0;
	};
}

#include "RasterPicture.hpp"

#endif
