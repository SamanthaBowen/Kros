#include "Space.hpp"

#include <algorithm>
#include <boost/qvm/vec_access.hpp>

#include "Unicorn/Xr/Geometry/Box.hpp"
#include "Unicorn/Xr/Widgets/Fencing/CubeFence.hpp"
#include "Unicorn/Xr/Widgets/Layouts/Volume/FreeformVolumeLayout.hpp"

using namespace std;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Fencing;
using namespace Unicorn::Xr::Widgets::Layouts;
using namespace Unicorn::Xr::Widgets::Layouts::Volume;

Space::Space()
{
	SetName("Unnamed Space");
	Space::SetLayout(make_shared<FreeformVolumeLayout>());
}

shared_ptr<const VolumeLayout> Space::GetLayout() const
{
	return static_pointer_cast<const VolumeLayout>(Container::GetLayout());
}

void Space::SetLayout(std::shared_ptr<Layouts::VolumeLayout> layout)
{
	Container::SetLayout(layout);
}

shared_ptr<Compartment> Space::CreateCompartment(const shared_ptr<Widget> &inner)
{
	return yield_shared(new class Compartment(inner, yield_shared(new CubeFence())));
}
