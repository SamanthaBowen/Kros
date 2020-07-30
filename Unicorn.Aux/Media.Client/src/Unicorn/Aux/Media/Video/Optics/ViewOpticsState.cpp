#include "ViewOpticsState.hpp"

using namespace std;
using namespace boost::qvm;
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
			return Fov(atan(leftBySensorSize), atan(rightBySensorSize), atan(topBySensorSize), atan(bottomBySensorSize));
		case Projection::Equidistance:
			// r = f * θ
			// θ = r/f
			return Fov(leftBySensorSize, rightBySensorSize, topBySensorSize, bottomBySensorSize);
		case Projection::Stereographic:
		case Projection::Equisolid:
		case Projection::Orthographic:
			// TODO: Implement.
			throw logic_error("Internal Unicorn Error: Projection not yet supported.");
	}

	throw logic_error("Invalid projection.");
}
