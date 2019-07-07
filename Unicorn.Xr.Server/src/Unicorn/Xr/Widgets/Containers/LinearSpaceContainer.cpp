#include "LinearSpaceContainer.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

LinearSpaceContainer::LinearSpaceContainer(const utf8 &name, ContentDirection direction, ContentLinearPosition gravity) :
	LinearContainer<SpaceContainer>(name, direction, gravity)
{
}

LinearSpaceContainer::LinearSpaceContainer(ContentDirection direction, ContentLinearPosition gravity) :
	LinearSpaceContainer("Linear Space Container", direction, gravity)
{
}
