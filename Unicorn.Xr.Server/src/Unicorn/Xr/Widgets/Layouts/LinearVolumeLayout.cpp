#include "LinearVolumeLayout.hpp"

#include <iterator>
#include <limits>

#include <boost/algorithm/clamp.hpp>
#include <boost/optional/optional.hpp>
#include <boost/qvm/vec_access.hpp>

#include "Unicorn/Xr/Widgets/Containers/Container.hpp"

using namespace std;

using boost::algorithm::clamp;
using boost::optional;
using boost::make_optional;
using namespace boost::qvm;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Layouts;

LinearVolumeLayout::LinearVolumeLayout(ContentDirection direction) :
	mDirection(direction)
{
}

bool LinearVolumeLayout::GetAllowUserMovement() const
{
	return true;
}

bool LinearVolumeLayout::GetAllowUserResizing() const
{
	return false;
}

ContentDirection LinearVolumeLayout::GetDirection() const
{
	return mDirection;
}

double OneWayClamp(double val, double clamp, double dir)
{
	if (dir == 0)
		return clamp;
	else if (dir < 0)
		return max(val, clamp);
	else
		return min(val, clamp);
}

Layout::Arrangement LinearVolumeLayout::ArrangeAll(shared_ptr<Container> container) const
{
	Arrangement a;

	auto containerSize = container->GetSize();
	auto containerHalfSize = containerSize/2;
	auto dir = GetDirection().GetPhysicalDirection(container->GetFlow());
	auto widgets = container->GetWidgetsByIndex();

	double widgetWidth = X(dir) == 0 ? X(containerSize) : X(containerSize)/widgets.size();
	double widgetHeight = Y(dir) == 0 ? Y(containerSize) : Y(containerSize)/widgets.size();
	double widgetDepth = Z(dir) == 0 ? Z(containerSize) : Z(containerSize)/widgets.size();

	double x = X(dir) * (-X(containerHalfSize) + widgetWidth/2);
	double y = Y(dir) * (-Y(containerHalfSize) + widgetHeight/2);
	double z = Z(dir) * (-Z(containerHalfSize) + widgetDepth/2);

	double dx = X(dir) * widgetWidth;
	double dy = Y(dir) * widgetHeight;
	double dz = Z(dir) * widgetDepth;

	optional<shared_ptr<Widget>> widgetPrevious = boost::none;

	for (auto itr = widgets.begin(); itr != widgets.end(); ++itr)
	{
		auto &&widget = *itr;
		optional<shared_ptr<Widget>> widgetNext = (itr + 1 != widgets.end()) ? make_optional(*(itr + 1)) : boost::none;

		double ox = 0;
		double oy = 0;
		double oz = 0;

		if (widgetPrevious && container->GetCompartment(*widgetPrevious)->GetGrabbed())
		{
			const auto &wpPos = (*widgetPrevious)->GetPosition();

			ox += OneWayClamp((x - dx) - X(wpPos), 0, X(dir));
			oy += OneWayClamp((y - dy) - Y(wpPos), 0, Y(dir));
			oz += OneWayClamp((z - dz) - Z(wpPos), 0, Z(dir));
		}

		if (widgetNext && container->GetCompartment(*widgetNext)->GetGrabbed())
		{
			const auto &wnPos = (*widgetNext)->GetPosition();

			ox += OneWayClamp((x + dx) - X(wnPos), 0, -X(dir));
			oy += OneWayClamp((y + dy) - Y(wnPos), 0, -Y(dir));
			oz += OneWayClamp((z + dz) - Z(wnPos), 0, -Z(dir));
		}

		const auto box = Box(Pose(x + ox, y + oy, z + oz), {{widgetWidth, widgetHeight, widgetDepth}});

		a.emplace
		(
			piecewise_construct,
			make_tuple(widget),
			make_tuple(box, container->GetIndexOfWidget(widget))
		);

		x += dx;
		y += dy;
		z += dz;

		widgetPrevious = widget;
	}

	return a;
}

Layout::Arrangement LinearVolumeLayout::ArrangeAdded(shared_ptr<Container> container, shared_ptr<Widget> addedWidget) const
{
	return ArrangeAll(container);
}

Layout::Arrangement LinearVolumeLayout::ArrangeMoved(shared_ptr<Container> container, shared_ptr<Widget> movedWidget) const
{
	// TODO: ArrangeMoved?

	return Arrangement();
}

Layout::Arrangement LinearVolumeLayout::ArrangeRemoved(shared_ptr<Container> container, shared_ptr<Widget> removedWidget) const
{
	return ArrangeAll(container);
}
