#include "Measurer.hpp"

Status Measurer::GetStatus() const
{
	return mStatus;
}

void Measurer::SetStatus(const Status &newStatus)
{
	Status oldStatus = exchange(mStatus, newStatus);

	mStatusChanged(oldStatus, newStatus);
}
