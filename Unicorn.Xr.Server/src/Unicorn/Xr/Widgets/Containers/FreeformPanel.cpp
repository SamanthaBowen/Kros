#include "FreeformPanel.hpp"

#include <boost/algorithm/clamp.hpp>

#include "Unicorn/Xr/Widgets/Compartment.hpp"

using namespace std;

using namespace boost::algorithm;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

FreeformPanel::FreeformPanel() :
	FreeformPanel("Freeform Panel")
{
}

FreeformPanel::FreeformPanel(const utf8 &name) :
	Panel2(name)
{
}

static inline void Constrict(const FreeformPanel &container, Box &box)
{
	double containerDepthHalf = Z(container.GetSize())/2;

	X(box.Pose.Orientation) = 0;
	Y(box.Pose.Orientation) = 0;

	if (mag(box.Pose.Orientation) == 0)
		box.Pose.Orientation = identity_quat<double>();
	else
		normalize(box.Pose.Orientation);

	Z(box.Pose.Position) = -containerDepthHalf + Z(box.Size)/2;
}

void FreeformPanel::AddWidget(const std::shared_ptr<Widget> &widget, bool keepPose)
{
	AddWidgetInternal(widget);

	if (!keepPose)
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

		auto box = Box(suggestedPose, addedSize);
		Constrict(*this, box);
		SetArrangementBox(widget, box);
	}
}

void FreeformPanel::AddWidget(const std::shared_ptr<Widget> &widget, const Box &box)
{
	AddWidgetInternal(widget);

	Box box2 = box;
	Constrict(*this, box2);
	SetArrangementBox(widget, box2);
}

void FreeformPanel::RemoveWidget(const std::shared_ptr<Widget> &widget)
{
	RemoveWidgetInternal(widget);
}

void FreeformPanel::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	auto containerSize = GetSize();
	auto containerHalfSize = containerSize/2;

	const double &minX = -X(containerHalfSize);
	const double &maxX = X(containerHalfSize);
	const double &minY = -Y(containerHalfSize);
	const double &maxY = Y(containerHalfSize);
	const double &minZ = -Z(containerHalfSize);
	const double &maxZ = Z(containerHalfSize);

	const auto &containerBox = Box(Pose(), containerSize);

	for (auto &&widget : GetWidgets())
	{
		auto box = GetArrangementBox(widget);
		Constrict(*this, box);

		bool arrange = false;
		double minXOff = numeric_limits<double>::infinity();
		double minYOff = numeric_limits<double>::infinity();
		double minZOff = numeric_limits<double>::infinity();
		double maxXOff = -numeric_limits<double>::infinity();
		double maxYOff = -numeric_limits<double>::infinity();
		double maxZOff = -numeric_limits<double>::infinity();

		for (auto &&corner : box.GetCorners())
		{
			minXOff = min(X(corner) - minX, minXOff);
			minYOff = min(Y(corner) - minY, minYOff);
			minZOff = min(Z(corner) - minZ, minZOff);
			maxXOff = max(X(corner) - maxX, maxXOff);
			maxYOff = max(Y(corner) - maxY, maxYOff);
			maxZOff = max(Z(corner) - maxZ, maxZOff);

			if (!containerBox.Contains(corner))
				arrange = true;
		}

		if (arrange)
		{
			// If it's too big to fit anyway, let's just center.

			if (-minXOff + maxXOff > 0)
				X(box.Pose.Position) = minXOff = maxXOff = 0;
			else
			{
				minXOff = min(minXOff, 0.0);
				maxXOff = max(maxXOff, 0.0);
			}

			if (-minYOff + maxYOff > 0)
				Y(box.Pose.Position) = minYOff = maxYOff = 0;
			else
			{
				minYOff = min(minYOff, 0.0);
				maxYOff = max(maxYOff, 0.0);
			}

			if (-minZOff + maxZOff > 0)
				Z(box.Pose.Position) = minZOff = maxZOff = 0;
			{
				minZOff = min(minZOff, 0.0);
				maxZOff = max(maxZOff, 0.0);
			}

			X(box.Pose.Position) = clamp(X(box.Pose.Position) - minXOff - maxXOff, minX, maxX);
			Y(box.Pose.Position) = clamp(Y(box.Pose.Position) - minYOff - maxYOff, minY, maxY);
			Z(box.Pose.Position) = clamp(Z(box.Pose.Position) - minZOff - maxZOff, minZ, maxZ);
		}

		SetArrangementBox(widget, box);
	}
}

void FreeformPanel::UpdateCompartment(const shared_ptr<Widget> &widget, const shared_ptr<Compartment> &compartment)
{
	if (GetAllowUserArrangement())
	{
		compartment->SetFenceVisible(true);
		compartment->SetAllowUserMovement(true);
		compartment->SetAllowUserResizing(true);
	}
	else
	{
		compartment->SetFenceVisible(false);
		compartment->SetAllowUserMovement(false);
		compartment->SetAllowUserResizing(false);
	}
}

void FreeformPanel::HandleCompartmentReleased(const std::shared_ptr<Widget> &widget)
{
	auto containerSize = GetSize();
	auto containerHalfSize = containerSize/2;

	const double &minX = -X(containerHalfSize);
	const double &maxX = X(containerHalfSize);
	const double &minY = -Y(containerHalfSize);
	const double &maxY = Y(containerHalfSize);
	const double &minZ = -Z(containerHalfSize);
	const double &maxZ = Z(containerHalfSize);

	const auto &containerBox = Box(Pose(), containerSize);

	auto box = GetArrangementBox(widget);
	Constrict(*this, box);

	bool arrange = false;
	double minXOff = numeric_limits<double>::infinity();
	double minYOff = numeric_limits<double>::infinity();
	double minZOff = numeric_limits<double>::infinity();
	double maxXOff = -numeric_limits<double>::infinity();
	double maxYOff = -numeric_limits<double>::infinity();
	double maxZOff = -numeric_limits<double>::infinity();

	for (auto &&corner : box.GetCorners())
	{
		minXOff = min(X(corner) - minX, minXOff);
		minYOff = min(Y(corner) - minY, minYOff);
		minZOff = min(Z(corner) - minZ, minZOff);
		maxXOff = max(X(corner) - maxX, maxXOff);
		maxYOff = max(Y(corner) - maxY, maxYOff);
		maxZOff = max(Z(corner) - maxZ, maxZOff);

		if (!containerBox.Contains(corner))
			arrange = true;
	}

	if (arrange)
	{
		// If it's too big to fit anyway, let's just center.

		if (-minXOff + maxXOff > 0)
			X(box.Pose.Position) = minXOff = maxXOff = 0;
		else
		{
			minXOff = min(minXOff, 0.0);
			maxXOff = max(maxXOff, 0.0);
		}

		if (-minYOff + maxYOff > 0)
			Y(box.Pose.Position) = minYOff = maxYOff = 0;
		else
		{
			minYOff = min(minYOff, 0.0);
			maxYOff = max(maxYOff, 0.0);
		}

		if (-minZOff + maxZOff > 0)
			Z(box.Pose.Position) = minZOff = maxZOff = 0;
		{
			minZOff = min(minZOff, 0.0);
			maxZOff = max(maxZOff, 0.0);
		}

		X(box.Pose.Position) = clamp(X(box.Pose.Position) - minXOff - maxXOff, minX, maxX);
		Y(box.Pose.Position) = clamp(Y(box.Pose.Position) - minYOff - maxYOff, minY, maxY);
		Z(box.Pose.Position) = clamp(Z(box.Pose.Position) - minZOff - maxZOff, minZ, maxZ);
	}

	SetArrangementBox(widget, box);
}
