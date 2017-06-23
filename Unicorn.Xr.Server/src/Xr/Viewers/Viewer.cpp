#include <cmath>
#include <boost/qvm/quat_operations.hpp>
#include "Viewer.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Viewers;

Viewer::Viewer() :
	Entity("Viewer")
{
}

Viewer::Viewer(const utf8 &name) :
	Entity(name)
{
}

void Viewer::LookAt(vec<double, 3> absoluteTarget)
{
	vec<double, 3> relativeTarget = absoluteTarget - GetAbsolutePosition();
	double angleYZ;

	const auto &quatZX = roty_quat(atan2(-Z(relativeTarget), -X(relativeTarget)));
	relativeTarget = quatZX * relativeTarget;
	const auto &quatYZ = rotx_quat(atan2(Y(relativeTarget), -Z(relativeTarget)));

	SetAbsoluteOrientation(boost::qvm::operator*(quatYZ, quatZX));
}
