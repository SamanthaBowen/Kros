#include "Panel.hpp"

#include <algorithm>
#include <boost/qvm/vec_access.hpp>

#include "Unicorn/Xr/Geometry/Box.hpp"
#include "Unicorn/Xr/Widgets/Fencing/SquareFence.hpp"
#include "Unicorn/Xr/Widgets/Layouts/Area/FreeformAreaLayout.hpp"

using namespace std;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Fencing;
using namespace Unicorn::Xr::Widgets::Layouts;
using namespace Unicorn::Xr::Widgets::Layouts::Area;

Panel::Panel()
{
	SetName("Unnamed Panel");
	Panel::SetLayout(make_shared<FreeformAreaLayout>());
}

shared_ptr<const AreaLayout> Panel::GetLayout() const
{
	return static_pointer_cast<const AreaLayout>(Container::GetLayout());
}

void Panel::SetLayout(std::shared_ptr<Layouts::AreaLayout> layout)
{
	Container::SetLayout(layout);
}

shared_ptr<Compartment> Panel::CreateCompartment(const shared_ptr<Widget> &inner)
{
	return yield_shared(new class Compartment(inner, yield_shared(new SquareFence())));
}
