#include "RelativeMeasurer.hpp"

using namespace std;
using namespace Unicorn::Aux::Geolocation;

RelativeMeasurer::RelativeMeasurer(const shared_ptr<Measurer> &originMeasurer)
{
	SetOriginMeasurer(originMeasurer);
}

void RelativeMeasurer::SetOriginMeasurer(const shared_ptr<Measurer> &originMeasurer)
{
	mOrigin = originMeasurer;
	UpdateStatus();
}

void RelativeMeasurer::SetRelativePose(const Pose &newRelativePose)
{
	auto oldRelative = exchange(mRelative, newRelativePose);
	mRelativeChanged(oldRelative, mRelative);
	UpdateStatus();
}

void RelativeMeasurer::UpdateStatus()
{
	SetStatus(mOrigin->GetStatus().OffsetBy(mRelative));
}
