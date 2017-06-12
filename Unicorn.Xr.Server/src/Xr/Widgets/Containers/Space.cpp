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

Space::Space() :
	mLayout(make_shared<FreeformVolumeLayout>())
{
	SetName("Unnamed Space");
}

shared_ptr<const VolumeLayout> Space::GetLayout() const
{
	return mLayout;
}

void Space::SetLayout(std::shared_ptr<Layouts::VolumeLayout> layout)
{
	mLayout = layout;

	const auto &arrangement = mLayout->ArrangeAll(static_pointer_cast<Container>(shared_from_this()));

	for (auto &&widgetAndBox : arrangement)
	{
		GetCompartment(widgetAndBox.first)->SetPose(widgetAndBox.second.Pose);
		GetCompartment(widgetAndBox.first)->SetSize(widgetAndBox.second.Size);
	}
}

void Space::HandleWidgetAdd(shared_ptr<Widget> widget)
{
	const auto &arrangement = mLayout->ArrangeAdded(static_pointer_cast<Container>(shared_from_this()), widget);

	for (auto &&widgetAndBox : arrangement)
	{
		GetCompartment(widgetAndBox.first)->SetPose(widgetAndBox.second.Pose);
		GetCompartment(widgetAndBox.first)->SetSize(widgetAndBox.second.Size);
	}
}

void Space::HandleWidgetRemove(shared_ptr<Widget> widget)
{
	const auto &arrangement = mLayout->ArrangeRemoved(static_pointer_cast<Container>(shared_from_this()), widget);

	for (auto &&widgetAndBox : arrangement)
	{
		GetCompartment(widgetAndBox.first)->SetPose(widgetAndBox.second.Pose);
		GetCompartment(widgetAndBox.first)->SetSize(widgetAndBox.second.Size);
	}
}
