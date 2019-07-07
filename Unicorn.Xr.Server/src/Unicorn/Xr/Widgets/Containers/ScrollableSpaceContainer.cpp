#include "ScrollableSpaceContainer.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

ScrollableSpaceContainer::ScrollableSpaceContainer() :
	ScrollableSpaceContainer("Scrollable Space Container")
{
}

ScrollableSpaceContainer::ScrollableSpaceContainer(const utf8 &name) :
	ScrollableContainer<SpaceContainer>(name)
{
}
