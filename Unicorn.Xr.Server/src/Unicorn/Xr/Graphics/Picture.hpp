#ifndef Unicorn_Xr_Graphics_Picture_hpp
#define Unicorn_Xr_Graphics_Picture_hpp

#include <memory>
#include <boost/qvm/vec.hpp>

namespace Unicorn
{
namespace Xr
{
namespace Graphics
{
	class RasterPicture;

	class Picture
	{
		public:
			virtual ~Picture() = default;

			virtual boost::qvm::vec<double, 2> GetPhysicalSize() const = 0;
			virtual std::shared_ptr<RasterPicture> Rasterize(double minimumPixelDensity) const = 0;
	};
}
}
}

#include "RasterPicture.hpp"

#endif
