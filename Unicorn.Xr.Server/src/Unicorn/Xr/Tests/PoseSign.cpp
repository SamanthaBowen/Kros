#include "PoseSign.hpp"

#include <string>

#include "Unicorn/Xr/Flow/ContentAlignment.hpp"
#include "Unicorn/Xr/Widgets/Features/Sources/AdapterSource.hpp"
#include "Unicorn/Xr/Widgets/Features/Sources/PropertySource.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::Sources;
using namespace Unicorn::Xr::Tests;

PoseSign::PoseSign() :
	Label
	(
		"Pose Sign",
		shared_ptr<Source<utf8>>(nullptr)
	)
{
	SetSource
	(
		make_shared<AdapterSource<utf8>>
		(
			static_pointer_cast<Source<Pose>>
			(
				make_shared<PropertySource<Pose>>
				(
					bind(&Entity::GetAbsolutePose, this),
					nullptr,
					bind(&Entity::AddAbsolutePoseChangedHandler<const PropertySource<Pose>::ValueChangedHandler &>, this, _1)
				)
			),
			[](auto &&pose) -> utf8
			{
				return
					"("
					"x=" + std::to_string(X(pose.Position)) + ", "
					"y=" + std::to_string(Y(pose.Position)) + ", "
					"z=" + std::to_string(Z(pose.Position)) +
					")\n"
					"("
					"qs=" + std::to_string(S(pose.Orientation)) + ", "
					"qx=" + std::to_string(X(pose.Orientation)) + ", "
					"qy=" + std::to_string(Y(pose.Orientation)) + ", "
					"qz=" + std::to_string(Z(pose.Orientation)) +
					")";
			},
			nullptr
		)
	);
}
