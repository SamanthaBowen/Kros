#include "RelativeMeasurer.hpp"

using namespace std;
using namespace Unicorn::Aux::Geolocation;

void RelativeMeasurer::SetOriginMeasurer(const std::shared_ptr<Measuerer> &originMeasurer) const
{
	mOrigin = originMeasurer;
	// TODO: Update.
}
