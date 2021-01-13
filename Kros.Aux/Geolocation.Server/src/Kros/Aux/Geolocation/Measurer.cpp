#include "Measurer.hpp"

using namespace std;
using namespace Unicorn::Aux::Geolocation;

Status Measurer::GetStatus() const
{
	return mStatus;
}

void Measurer::SetStatus(const Status &newStatus)
{
	Status oldStatus = exchange(mStatus, newStatus);

	mStatusChanged(oldStatus, newStatus);
}
