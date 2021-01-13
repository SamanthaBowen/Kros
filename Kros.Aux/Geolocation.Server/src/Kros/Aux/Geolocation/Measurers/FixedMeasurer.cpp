#include "FixedMeasurer.hpp"

using namespace std;
using namespace Kros::Aux::Geolocation;

FixedMeasurer::FixedMeasurer(const Status &fixedStatus)
{
	SetStatus(fixedStatus);
}
