#include <iterator>
#include <boost/qvm/vec_access.hpp>

#include "../Containers/Container.hpp"
#include "FreeformVolumeLayout.hpp"

using namespace std;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Layouts;

template <typename T>
constexpr const T &clamp(const T &val, const T &low, const T &high)
{
	return max(low, min(val, high));
}

bool FreeformVolumeLayout::GetAllowUserMovement() const
{
	return true;
}

bool FreeformVolumeLayout::GetAllowUserResizing() const
{
	return true;
}

Layout::Arrangement FreeformVolumeLayout::ArrangeAll(shared_ptr<Container> container) const
{
	Arrangement a;

	auto containerSize = container->GetSize();
	auto containerHalfSize = containerSize/2;

	const double &minX = -X(containerHalfSize);
	const double &maxX = X(containerHalfSize);
	const double &minY = -Y(containerHalfSize);
	const double &maxY = Y(containerHalfSize);
	const double &minZ = -Z(containerHalfSize);
	const double &maxZ = Z(containerHalfSize);

	for (auto &&widget : container->GetWidgets())
	{
		Pose pose = widget->GetPose();
		const auto &containerBox = Box(Pose(), containerSize);
		const auto &box = Box(pose, container->GetWidgetArrangementSize(widget));

		if (!containerBox.Contains(box))
		{
			pose.Position -= box.GetContainmentOffsetFrom(containerBox);
			X(pose.Position) = clamp(X(pose.Position), minX, maxX);
			Y(pose.Position) = clamp(Y(pose.Position), minY, maxY);
			Z(pose.Position) = clamp(Z(pose.Position), minZ, maxZ);

			a[widget] = Box(pose, container->GetWidgetArrangementSize(widget));
		}
	}

	return a;
}

Layout::Arrangement FreeformVolumeLayout::ArrangeAdded(shared_ptr<Container> container, shared_ptr<Widget> addedWidget) const
{
	auto current = container->GetWidgets();

	double minX = 0, maxX = 0;
	double minY = 0, maxY = 0;
	double minZ = 0, maxZ = 0;

	for (auto &&someWidget : current)
	{
		if (someWidget != addedWidget)
		{
			auto &&somePosition = someWidget->GetPose().Position;
			auto &&someSizeHalf = container->GetWidgetArrangementSize(someWidget)/2;

			minX = min(minX, X(somePosition) - X(someSizeHalf));
			maxX = max(maxX, X(somePosition) + X(someSizeHalf));

			minY = min(minY, Y(somePosition) - Y(someSizeHalf));
			maxY = max(maxY, Y(somePosition) + Y(someSizeHalf));

			minZ = min(minZ, Z(somePosition) - Z(someSizeHalf));
			maxZ = max(maxZ, Z(somePosition) + Z(someSizeHalf));
		}
	}

	double midX = (minX + maxX)/2;
	double midY = (minY + maxY)/2;
	double midZ = (minZ + maxZ)/2;

	double deltaX = maxX - minX;
	double deltaY = maxY - minY;
	double deltaZ = maxZ - minZ;

	Pose suggestedPose;
	const auto &addedSize = container->GetWidgetArrangementSize(addedWidget);

	if (deltaX <= deltaY && deltaX <= deltaZ)
	{
		double cellWidthDiv2 = X(addedSize)/2;

		if (midX < 0)
			suggestedPose = Pose(maxX + cellWidthDiv2, midY, midZ);
		else
			suggestedPose = Pose(minX - cellWidthDiv2, midY, midZ);
	}
	else if (deltaY <= deltaX && deltaY <= deltaZ)
	{
		double cellHeightDiv2 = Y(addedSize)/2;

		if (midY < 0)
			suggestedPose = Pose(midX, maxY + cellHeightDiv2, midZ);
		else
			suggestedPose = Pose(midX, minY - cellHeightDiv2, midZ);
	}
	else
	{
		double cellDepthDiv2 = Z(addedSize)/2;

		if (midZ < 0)
			suggestedPose = Pose(midX, midY, maxZ + cellDepthDiv2);
		else
			suggestedPose = Pose(midX, midY, minZ - cellDepthDiv2);
	}

	Arrangement a;

	a[addedWidget] = Box(suggestedPose, addedSize);
	return a;
}

Layout::Arrangement FreeformVolumeLayout::ArrangeRemoved(shared_ptr<Container> container, shared_ptr<Widget> removedWidget) const
{
	return Arrangement();
}
