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

#include "PoseSign.hpp"

#include <string>

#include "Kros/XrUi/Sources/AdapterSource.hpp"
#include "Kros/XrUi/Sources/PropertySource.hpp"

using namespace std;
using namespace std::placeholders;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::XrUi::Tests;

// TODO: Move to printing utilities.
namespace
{
	string ToString(boost::units::quantity<boost::units::si::length> length)
	{
		return std::to_string(length / boost::units::si::meters) + "m";
	}
}

PoseSign::PoseSign(Space space) :
	PoseSign(move(space), nullptr)
{
}

PoseSign::PoseSign(Space space, const shared_ptr<Entity> &trackedEntity) :
	Label
	(
		"Pose Sign",
		shared_ptr<Source<utf8>>(nullptr)
	),
	mTrackedEntity(trackedEntity)
{
	Entity *const trackedEntityRaw =
		trackedEntity ? trackedEntity.get() : this;

	SetSource
	(
		make_shared<AdapterSource<utf8>>
		(
			static_pointer_cast<Source<optional<Pose>>>
			(
				std::make_shared<PropertySource<optional<Pose>>>
				(
					bind(&Space::GetRelationPose, trackedEntityRaw->GetSpace(), space),
					nullptr,
					bind(&Space::AddRelativePoseChangedHandler<const PropertySource<optional<Pose>>::ValueChangedHandler &>, trackedEntityRaw->GetSpace(), space, _1)
				)
			),
			[](auto &&pose) -> utf8
			{
				if (pose)
				{
					return
						"("
						"x=" + ToString(X(pose->Position)) + ", "
						"y=" + ToString(Y(pose->Position)) + ", "
						"z=" + ToString(Z(pose->Position)) +
						")\n"
						"("
						"qs=" + std::to_string(S(pose->Orientation)) + ", "
						"qx=" + std::to_string(X(pose->Orientation)) + ", "
						"qy=" + std::to_string(Y(pose->Orientation)) + ", "
						"qz=" + std::to_string(Z(pose->Orientation)) +
						")";
				}
				else
					return "No Spatial Relation";
			},
			nullptr
		)
	);
}

PoseSign::~PoseSign()
{
	// HACK: Ideally, the source would have lambda captures for tracked entities besides this, but I'm lazy.
	SetSource(nullptr);
}
