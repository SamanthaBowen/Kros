#include "FixedMeasurer.hpp"

using namespace std;
using namespace Unicorn::Aux::Geolocation;

FixedMeasurer::FixedMeasurer(const Status &fixedStatus)
{
	SetStatus(fixedStatus);
}
