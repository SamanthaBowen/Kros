#include "SpaceContainer.hpp"
#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Fencing/CubeFence.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Fencing;

SpaceContainer::SpaceContainer(const utf8 &name) :
	Container(name)
{
}

unique_ptr<Compartment> SpaceContainer::CreateCompartment(Widget *widget) const
{
	return unique_ptr<Compartment>(new Compartment(widget, make_unique<CubeFence>()));
}
