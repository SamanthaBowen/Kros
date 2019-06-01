#include "LinearSpace.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

LinearSpace::LinearSpace(const utf8 &name, ContentDirection direction, ContentLinearPosition gravity) :
	LinearContainer<SpaceContainer>(name, direction, gravity)
{
}

LinearSpace::LinearSpace(ContentDirection direction, ContentLinearPosition gravity) :
	LinearSpace("Linear Space", direction, gravity)
{
}
