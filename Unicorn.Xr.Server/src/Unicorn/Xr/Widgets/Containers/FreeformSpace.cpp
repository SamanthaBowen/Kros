#include "FreeformSpace.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

void FreeformSpace::AddWidget(const std::shared_ptr<Widget> &widget, bool keepPose)
{
	if (keepPose)
		AddWidgetInternal(widget);
	else
	{
		auto current = GetWidgets();

		double minX = 0, maxX = 0;
		double minY = 0, maxY = 0;
		double minZ = 0, maxZ = 0;

		for (auto &&someWidget : current)
		{
			auto &&somePosition = someWidget->GetPose().Position;
			auto &&someSizeHalf = GetArrangementSize(someWidget)/2;

			minX = min(minX, X(somePosition) - X(someSizeHalf));
			maxX = max(maxX, X(somePosition) + X(someSizeHalf));

			minY = min(minY, Y(somePosition) - Y(someSizeHalf));
			maxY = max(maxY, Y(somePosition) + Y(someSizeHalf));

			minZ = min(minZ, Z(somePosition) - Z(someSizeHalf));
			maxZ = max(maxZ, Z(somePosition) + Z(someSizeHalf));
		}

		double midX = (minX + maxX)/2;
		double midY = (minY + maxY)/2;
		double midZ = (minZ + maxZ)/2;

		double deltaX = maxX - minX;
		double deltaY = maxY - minY;
		double deltaZ = maxZ - minZ;

		Pose suggestedPose;
		const auto &addedSize = GetArrangementSize(widget);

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

		const auto box = Box(suggestedPose, addedSize);

		AddWidget(widget, box);
	}
}

void FreeformSpace::AddWidget(const std::shared_ptr<Widget> &widget, const Box &box)
{
	AddWidgetInternal(widget);
	SetArrangementBox(widget, box);
}

void FreeformSpace::RemoveWidget(const std::shared_ptr<Widget> &widget)
{
	RemoveWidgetInternal(widget);
}
