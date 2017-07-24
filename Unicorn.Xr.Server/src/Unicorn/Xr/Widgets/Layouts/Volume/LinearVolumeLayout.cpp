#include "LinearVolumeLayout.hpp"

#include <iterator>
#include <limits>
#include <map>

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
using namespace Unicorn::Xr::Widgets::Layouts::Volume;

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

static inline double cwise_product_sum(const vec<double, 3> &a, const vec<double, 3> &b)
{
	return + X(a) * X(b) + Y(a) * Y(b) + Z(a) * Z(b);
}

static inline double OneWayClamp(double val, double clamp, double dir)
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

	auto widgetsByIndex = container->GetWidgetsByIndex();
	multimap<double, shared_ptr<Widget>> widgetsByL;
	bool isAnyWidgetGrabbed = false;

	for (auto &&widget : widgetsByIndex)
	{
		widgetsByL.insert(make_pair(cwise_product_sum(dir, widget->GetPosition()), widget));

		if (!isAnyWidgetGrabbed && container->GetCompartment(widget)->GetGrabbed())
			isAnyWidgetGrabbed = true;
	}

	double widgetWidth = X(dir) == 0 ? X(containerSize) : X(containerSize)/widgetsByIndex.size();
	double widgetHeight = Y(dir) == 0 ? Y(containerSize) : Y(containerSize)/widgetsByIndex.size();
	double widgetDepth = Z(dir) == 0 ? Z(containerSize) : Z(containerSize)/widgetsByIndex.size();

	double x = X(dir) * (-X(containerHalfSize) + widgetWidth/2);
	double y = Y(dir) * (-Y(containerHalfSize) + widgetHeight/2);
	double z = Z(dir) * (-Z(containerHalfSize) + widgetDepth/2);

	double dx = X(dir) * widgetWidth;
	double dy = Y(dir) * widgetHeight;
	double dz = Z(dir) * widgetDepth;

	if (isAnyWidgetGrabbed)
	{
		shared_ptr<Widget> widgetPrevious = nullptr;

		for (auto itr = widgetsByL.begin(); itr != widgetsByL.end(); /* increment during loop */)
		{
			auto &&widget = itr->second;
			shared_ptr<Widget> widgetNext = nullptr;

			if (++itr != widgetsByL.end())
				widgetNext = itr->second;

			double ox = 0;
			double oy = 0;
			double oz = 0;

			if (widgetPrevious && container->GetCompartment(widgetPrevious)->GetGrabbed())
			{
				const auto &wpPos = widgetPrevious->GetPosition();

				ox += OneWayClamp((x - dx) - X(wpPos), 0, X(dir));
				oy += OneWayClamp((y - dy) - Y(wpPos), 0, Y(dir));
				oz += OneWayClamp((z - dz) - Z(wpPos), 0, Z(dir));
			}

			if (widgetNext && container->GetCompartment(widgetNext)->GetGrabbed())
			{
				const auto &wnPos = widgetNext->GetPosition();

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
	}
	else
	{
		for (size_t i = 0; i < widgetsByIndex.size(); ++i)
		{
			auto &&widget = widgetsByIndex[i];
			const auto box = Box(Pose(x, y, z), {{widgetWidth, widgetHeight, widgetDepth}});

			a.emplace
			(
				piecewise_construct,
				make_tuple(widget),
				make_tuple(box, i)
			);

			x += dx;
			y += dy;
			z += dz;
		}
	}

	return a;
}

Layout::Arrangement LinearVolumeLayout::ArrangeAdded(shared_ptr<Container> container, shared_ptr<Widget> addedWidget) const
{
	return ArrangeAll(container);
}

Layout::Arrangement LinearVolumeLayout::ArrangeMoved(shared_ptr<Container> container, shared_ptr<Widget> movedWidget) const
{
	Arrangement a;

	auto dir = GetDirection().GetPhysicalDirection(container->GetFlow());
	auto widgetsByIndex = container->GetWidgetsByIndex();
	multimap<double, shared_ptr<Widget>> widgetsByL;

	for (auto &&widget : widgetsByIndex)
		widgetsByL.insert(make_pair(cwise_product_sum(dir, widget->GetPosition()), widget));

	size_t i = 0;

	for (auto &&widgetPair : widgetsByL)
	{
		auto &&widget = widgetPair.second;

		if (widget == movedWidget)
		{
			a.emplace
			(
				piecewise_construct,
				make_tuple(movedWidget),
				make_tuple
				(
					Box(movedWidget->GetPose(), container->GetWidgetArrangementSize(movedWidget)),
					i
				)
			);

			return a;
		}

		++i;
	}

	return a;
}

Layout::Arrangement LinearVolumeLayout::ArrangeRemoved(shared_ptr<Container> container, shared_ptr<Widget> removedWidget) const
{
	return ArrangeAll(container);
}
