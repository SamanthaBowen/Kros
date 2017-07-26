#include "LinearSpace.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

LinearSpace::LinearSpace(const utf8 &name, ContentDirection direction) :
	LinearContainer<Space>(name, direction)
{
}

LinearSpace::LinearSpace(ContentDirection direction) :
	LinearSpace("Linear Space", direction)
{
}
