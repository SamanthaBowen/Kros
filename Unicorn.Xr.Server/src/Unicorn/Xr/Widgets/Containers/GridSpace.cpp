#include "GridSpace.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

GridSpace::GridSpace() :
	GridSpace("Grid Space")
{
}

GridSpace::GridSpace(const utf8 &name) :
	GridContainer<Space>(name)
{
}

void GridSpace::AddWidget(const shared_ptr<Widget> &widget, const Placement &placement, ContentAlignment alignment)
{
	GridContainer::AddWidget(widget, GridContainer::Placement{placement.Index, placement.Span}, alignment);
}
