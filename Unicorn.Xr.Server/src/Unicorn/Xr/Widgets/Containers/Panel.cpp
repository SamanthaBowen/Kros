#include "Panel.hpp"
#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Fencing/SquareFence.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Fencing;

Panel::Panel(const utf8 &name) :
	Container(name)
{
}

unique_ptr<Compartment> Panel::CreateCompartment(Widget *widget)
{
	return unique_ptr<Compartment>(new Compartment(widget, make_unique<SquareFence>(), this));
}
