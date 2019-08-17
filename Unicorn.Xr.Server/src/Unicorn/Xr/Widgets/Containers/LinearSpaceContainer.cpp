#include "LinearSpaceContainer.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

LinearSpaceContainer::LinearSpaceContainer
(
	const utf8 &name, Layout::Direction direction, Layout::LinearAlignment gravity
) :
	LinearContainer<SpaceContainer>(name, direction, gravity)
{
}

LinearSpaceContainer::LinearSpaceContainer(Layout::Direction direction, Layout::LinearAlignment gravity) :
	LinearSpaceContainer("Linear Space Container", direction, gravity)
{
}
