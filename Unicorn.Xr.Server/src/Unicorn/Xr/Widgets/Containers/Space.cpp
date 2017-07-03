#include <algorithm>
#include <boost/qvm/vec_access.hpp>

#include "../../Geometry/Box.hpp"
#include "../Layouts/FreeformVolumeLayout.hpp"
#include "Space.hpp"

using namespace std;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Layouts;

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
