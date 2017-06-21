#ifndef Unicorn_Xr_Geometry_detail_BoxSphere_hpp
#define Unicorn_Xr_Geometry_detail_BoxSphere_hpp

#include "../Box.hpp"
#include "../Sphere.hpp"

namespace Unicorn
{
	namespace Xr
	{
		namespace Geometry
		{
			namespace detail
			{
				template <int I>
				inline bool BoxSphereContainmentCheck(const boost::qvm::vec<double, 3> &boxHalfSize, const Sphere &sphere)
				{
					double sphCenter = boost::qvm::A<I>(sphere.Center);

					return
						(-boost::qvm::A<I>(boxHalfSize) <= sphCenter - sphere.Radius) &&
						(sphCenter + sphere.Radius <= boost::qvm::A<I>(boxHalfSize));
				}

				template <int I>
				inline bool BoxSphereIntersectionCheck(const boost::qvm::vec<double, 3> &boxHalfSize, const Sphere &sphere)
				{
					double sphCenter = boost::qvm::A<I>(sphere.Center);

					return
						(
							(-boost::qvm::A<I>(boxHalfSize) <= sphCenter - sphere.Radius) &&
							(sphCenter - sphere.Radius <= boost::qvm::A<I>(boxHalfSize))
						) ||
						(
							(-boost::qvm::A<I>(boxHalfSize) <= sphCenter + sphere.Radius) &&
							(sphCenter + sphere.Radius <= boost::qvm::A<I>(boxHalfSize))
						);
				}
			}
		}
	}
}

#endif
