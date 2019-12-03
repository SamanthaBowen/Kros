#include "Viewer.hpp"

#include <cmath>
#include <boost/qvm/quat_operations.hpp>

#include "XrUiSession.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;

Viewer::Viewer() :
	Viewer("Viewer")
{
}

Viewer::Viewer(const utf8 &name) :
	Entity(name)
{
	XrUiSession::GetInstance().mViewers.push_back(this);
}

Viewer::~Viewer()
{
	auto &viewers = XrUiSession::GetInstance().mViewers;

	for (auto itr = viewers.begin(); itr != viewers.end(); ++itr)
	{
		if (*itr == this)
		{
			viewers.erase(itr);

			// Iterators invalid, break.
			break;
		}
	}
}

void Viewer::LookAt(const vec<Length, 3> &absoluteTarget)
{
	auto relativeTarget = absoluteTarget - GetAbsolutePosition();

	// TODO: It would be nice if atan2 worked for quantities (which it should since atan2 sort of divides).
	const quat<double> quatZX = roty_quat(atan2(double(-Z(relativeTarget) / si::meters), double(-X(relativeTarget) / si::meters)));
	relativeTarget = quatZX * relativeTarget;
	const quat<double> quatYZ = rotx_quat(atan2(double(Y(relativeTarget) / si::meters), double(-Z(relativeTarget) / si::meters)));

	SetAbsoluteOrientation(quatYZ * quatZX);
}
