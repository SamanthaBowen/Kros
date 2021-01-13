#include "Measurer.hpp"

using namespace std;
using namespace Kros::Aux::Geolocation;

Status Measurer::GetStatus() const
{
	return mStatus;
}

void Measurer::SetStatus(const Status &newStatus)
{
	Status oldStatus = exchange(mStatus, newStatus);

	mStatusChanged(oldStatus, newStatus);
}
