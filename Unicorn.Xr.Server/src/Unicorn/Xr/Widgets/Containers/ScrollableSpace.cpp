#include "ScrollableSpace.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

ScrollableSpace::ScrollableSpace() :
	ScrollableSpace("Scrollable Space")
{
}

ScrollableSpace::ScrollableSpace(const utf8 &name) :
	ScrollableContainer<SpaceContainer>(name)
{
}
