#include "ViewOpticsState.hpp"

#include <boost/qvm/vec_access.hpp>

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Geometry;
using namespace Unicorn::Aux::Media::Video::Optics;

Fov ViewOpticsState::GetFov() const
{
	// r = Size/2 +- Offset
	// r/Size = 1/2 +- Offset = 0.5 +- mPrincipalOffsetBySensorSize
	// r/f = r/(mFocalLengthsBySensorSize*Size) = (r/Size)/mFocalLengthsBySensorSize = (0.5 +- mPrincipalOffsetBySensorSize)/mFocalLengthsBySensorSize
	double leftBySensorSize = (-0.5 - X(mPrincipalOffsetBySensorSize))/X(mFocalLengthsBySensorSize);
	double rightBySensorSize = (0.5 - X(mPrincipalOffsetBySensorSize))/X(mFocalLengthsBySensorSize);
	double topBySensorSize = (0.5 - Y(mPrincipalOffsetBySensorSize))/Y(mFocalLengthsBySensorSize);
	double bottomBySensorSize = (-0.5 - Y(mPrincipalOffsetBySensorSize))/Y(mFocalLengthsBySensorSize);

	switch (GetProjection())
	{
		case Projection::Rectilinear:
			// r = f * tan(θ)
			// θ = atan(r/f)
			return
				Fov
				(
					atan(leftBySensorSize) * si::radians,
					atan(rightBySensorSize) * si::radians,
					atan(topBySensorSize) * si::radians,
					atan(bottomBySensorSize) * si::radians
				);
			break;
		case Projection::Equidistance:
			// r = f * θ
			// θ = r/f
			return
				Fov
				(
					leftBySensorSize * si::radians,
					rightBySensorSize * si::radians,
					topBySensorSize * si::radians,
					bottomBySensorSize * si::radians
				);
			break;
		case Projection::Stereographic:
		case Projection::Equisolid:
		case Projection::Orthographic:
			// TODO: Implement.
			throw logic_error("Internal Unicorn Error: Projection not yet supported.");
			break;
	}

	throw logic_error("Invalid projection.");
}
