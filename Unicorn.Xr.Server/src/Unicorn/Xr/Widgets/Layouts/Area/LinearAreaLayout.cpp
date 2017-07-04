#include "LinearAreaLayout.hpp"

#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/quat_operations.hpp>

#include "Unicorn/Xr/Widgets/Containers/Container.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Layouts;
using namespace Unicorn::Xr::Widgets::Layouts::Area;

LinearAreaLayout::LinearAreaLayout(ContentDirection direction) :
	mVolumeLayout(direction)
{
}

bool LinearAreaLayout::GetAllowUserMovement() const
{
	return mVolumeLayout.GetAllowUserMovement();
}

bool LinearAreaLayout::GetAllowUserResizing() const
{
	return mVolumeLayout.GetAllowUserResizing();
}

ContentDirection LinearAreaLayout::GetDirection() const
{
	return mVolumeLayout.GetDirection();
}

namespace
{
	inline void Constrict(shared_ptr<Container> container, Layout::Arrangement &arrangement)
	{
		double containerDepthHalf = Z(container->GetSize())/2;

		for (auto &&widget : container->GetWidgets())
		{
			if (arrangement.count(widget) == 0)
			{
				arrangement.emplace
				(
					piecewise_construct,
					make_tuple(widget),
					make_tuple(Box(widget->GetPose(), container->GetWidgetArrangementSize(widget)), container->GetIndexOfWidget(widget))
				);
			}

			auto &suggestion = arrangement.at(widget);
			auto &pose = suggestion.Box.Pose;

			X(pose.Orientation) = 0;
			Y(pose.Orientation) = 0;

			if (mag(pose.Orientation) == 0)
				pose.Orientation = identity_quat<double>();
			else
				normalize(pose.Orientation);

			Z(suggestion.Box.Size) = Z(container->GetWidgetArrangementSize(widget));
			Z(pose.Position) = -containerDepthHalf + Z(suggestion.Box.Size)/2;
		}
	}
}

Layout::Arrangement LinearAreaLayout::ArrangeAll(shared_ptr<Container> container) const
{
	auto a = mVolumeLayout.ArrangeAll(container);

	Constrict(container, a);
	return a;
}

Layout::Arrangement LinearAreaLayout::ArrangeAdded(shared_ptr<Container> container, shared_ptr<Widget> addedWidget) const
{
	auto a = mVolumeLayout.ArrangeAdded(container, addedWidget);

	Constrict(container, a);
	return a;
}

Layout::Arrangement LinearAreaLayout::ArrangeMoved(shared_ptr<Container> container, shared_ptr<Widget> movedWidget) const
{
	auto a = mVolumeLayout.ArrangeMoved(container, movedWidget);

	Constrict(container, a);
	return a;
}

Layout::Arrangement LinearAreaLayout::ArrangeRemoved(shared_ptr<Container> container, shared_ptr<Widget> removedWidget) const
{
	auto a = mVolumeLayout.ArrangeRemoved(container, removedWidget);

	Constrict(container, a);
	return a;
}
