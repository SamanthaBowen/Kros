#define BOOST_BIND_NO_PLACEHOLDERS

#include "PoseSign.hpp"

#include <string>

#include "Unicorn/Xr/Sources/AdapterSource.hpp"
#include "Unicorn/Xr/Sources/PropertySource.hpp"

using namespace std;
using namespace std::placeholders;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Tests;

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
				make_shared<PropertySource<optional<Pose>>>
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
					const auto positionInMeters = pose->GetPositionInMeters();

					return
						"("
						"x=" + std::to_string(X(positionInMeters)) + "m" ", "
						"y=" + std::to_string(Y(positionInMeters)) + "m" ", "
						"z=" + std::to_string(Z(positionInMeters)) + "m"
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
