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
		auto &&compartment = container->GetCompartment(widget);
		Pose pose = compartment->GetPose();

		if (!Box(Pose(), containerSize).Contains(pose.Position))
		{
			X(pose.Position) = clamp(X(pose.Position), minX, maxX);
			Y(pose.Position) = clamp(Y(pose.Position), minY, maxY);
			Z(pose.Position) = clamp(Z(pose.Position), minZ, maxZ);

			a[widget] = Box(pose, compartment->GetSize());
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
			auto someCompartment = container->GetCompartment(someWidget);

			auto &&somePosition = someCompartment->GetPose().Position;
			auto &&someSizeHalf = someCompartment->GetSize()/2;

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
	const auto &addedCompartment = container->GetCompartment(addedWidget);

	if (deltaX <= deltaY && deltaX <= deltaZ)
	{
		double cellWidthDiv2 = X(addedCompartment->GetSize())/2;

		if (midX < 0)
			suggestedPose = Pose(maxX + cellWidthDiv2, midY, midZ);
		else
			suggestedPose = Pose(minX - cellWidthDiv2, midY, midZ);
	}
	else if (deltaY <= deltaX && deltaY <= deltaZ)
	{
		double cellHeightDiv2 = Y(addedCompartment->GetSize())/2;

		if (midY < 0)
			suggestedPose = Pose(midX, maxY + cellHeightDiv2, midZ);
		else
			suggestedPose = Pose(midX, minY - cellHeightDiv2, midZ);
	}
	else
	{
		double cellDepthDiv2 = Z(addedCompartment->GetSize())/2;

		if (midZ < 0)
			suggestedPose = Pose(midX, midY, maxZ + cellDepthDiv2);
		else
			suggestedPose = Pose(midX, midY, minZ - cellDepthDiv2);
	}

	Arrangement a;

	a[addedWidget] = Box(suggestedPose, addedCompartment->GetSize());
	return a;
}

Layout::Arrangement FreeformVolumeLayout::ArrangeRemoved(shared_ptr<Container> container, shared_ptr<Widget> removedWidget) const
{
	return Arrangement();
}
