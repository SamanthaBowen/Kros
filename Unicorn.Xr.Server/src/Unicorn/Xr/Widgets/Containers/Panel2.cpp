#include "Panel2.hpp"
#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Fencing/SquareFence.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Fencing;

Panel2::Panel2(const utf8 &name) :
	Container2(name)
{
}

shared_ptr<Compartment> Panel2::CreateCompartment(const shared_ptr<Widget> &widget) const
{
	return yield_shared(new Compartment(widget, yield_shared(new SquareFence())));
}
