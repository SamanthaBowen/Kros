/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "RelativeMeasurer.hpp"

using namespace std;
using namespace Kros::Aux::Geolocation;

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
