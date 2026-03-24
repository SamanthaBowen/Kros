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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "EarthView.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Aux::Geolocation;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Geolocation;

EarthView::EarthView(Earth *earth, const shared_ptr<Measurer> &originMeasurer) :
	mEarth(AddChild(earth)),
	mOriginMeasurer(originMeasurer),
	mDefaultEarthPose()
{
	mOriginMeasurer->AddStatusChangedHandler
	(
		bind(&EarthView::HandleOriginStatusChanged, this, _2)
	);

	HandleOriginStatusChanged(originMeasurer->GetStatus());
}

void EarthView::HandleOriginStatusChanged(const Status &newStatus)
{
	mEarth->SetPose(mDefaultEarthPose.RelativeTo(Pose(newStatus)));
}
