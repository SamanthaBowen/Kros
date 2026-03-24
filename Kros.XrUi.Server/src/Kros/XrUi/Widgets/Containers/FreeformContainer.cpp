/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "FreeformContainer.hpp"

#include <boost/algorithm/clamp.hpp>

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

using namespace std;

using namespace boost::algorithm;
using namespace boost::qvm;

using namespace Kros::Utils::Geometry;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;

FreeformContainer::FreeformContainer() :
	FreeformContainer("Freeform Container")
{
}

FreeformContainer::FreeformContainer(utf8 name) :
	SimpleContainer(move(name)),
	mArrangeableDimensions(true, true, true)
{
}

FreeformContainer::~FreeformContainer()
{
}

void FreeformContainer::AddWidgetImpl(Widget *widget, bool keepPose)
{
	constexpr auto zeroLen = Length::from_value(0);

	if (!keepPose)
	{
		auto current = GetWidgets();

		auto minX = zeroLen, maxX = zeroLen;
		auto minY = zeroLen, maxY = zeroLen;
		auto minZ = zeroLen, maxZ = zeroLen;

		// Accumulate max dimensions occupied.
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

		AddWidgetInternal(widget);
		UpdateWidgetRules(widget);

		const auto midX = (minX + maxX)/2;
		const auto midY = (minY + maxY)/2;
		const auto midZ = (minZ + maxZ)/2;

		const auto deltaX = maxX - minX;
		const auto deltaY = maxY - minY;
		const auto deltaZ = maxZ - minZ;

		Pose suggestedPose;
		const auto suggestedSize =
			GetArrangementSize(widget);

		if (deltaX <= deltaY && deltaX <= deltaZ)
		{
			const auto cellWidthDiv2 = X(suggestedSize)/2;

			if (midX < 0*m)
				suggestedPose = Pose(maxX + cellWidthDiv2, midY, midZ);
			else
				suggestedPose = Pose(minX - cellWidthDiv2, midY, midZ);
		}
		else if (deltaY <= deltaX && deltaY <= deltaZ)
		{
			const auto cellHeightDiv2 = Y(suggestedSize)/2;

			if (midY < 0*m)
				suggestedPose = Pose(midX, maxY + cellHeightDiv2, midZ);
			else
				suggestedPose = Pose(midX, minY - cellHeightDiv2, midZ);
		}
		else
		{
			const auto cellDepthDiv2 = Z(suggestedSize)/2;

			if (midZ < 0*m)
				suggestedPose = Pose(midX, midY, maxZ + cellDepthDiv2);
			else
				suggestedPose = Pose(midX, midY, minZ - cellDepthDiv2);
		}

		auto box = Box(suggestedPose, suggestedSize);
		ConstrictDimensions(box);
		SetArrangementBox(widget, box);
	}
	else
	{
		AddWidgetInternal(widget);
		UpdateWidgetRules(widget);
	}

	InvalidateLayoutWidgetConstraints(widget);
}

void FreeformContainer::RemoveWidget(Widget *widget)
{
	RemoveWidgetInternal(widget);
	InvalidateLayoutTotalConstraints();
}

void FreeformContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	UpdateLayout();

	for (auto &&widget : GetWidgets())
		ConstrainWidget(widget);
}

void FreeformContainer::HandleWidgetReleased(Widget *widget)
{
	ConstrainWidget(widget);
	InvalidateLayoutWidgetConstraints(widget);
}

void FreeformContainer::UpdateWidgetRules(Widget *widget)
{
	SetWidgetProgrammerMovable(widget, true);
	SetWidgetUserMovable(widget, true);
}

void FreeformContainer::UpdateLayoutWidgetConstraints(const Widget *widget)
{
}

void FreeformContainer::UpdateLayoutTotalConstraints()
{
	constexpr auto zeroLength = Length::from_value(0);
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	Length minimumSizeLength = zeroLength;
	auto minX = zeroLength;
	auto maxX = zeroLength;
	auto minY = zeroLength;
	auto maxY = zeroLength;
	auto minZ = zeroLength;
	auto maxZ = zeroLength;

	X(mSizeAllocations).Reset();
	Y(mSizeAllocations).Reset();
	Z(mSizeAllocations).Reset();

	for (auto *const widget : GetWidgets())
	{
		const auto widgetArrangementSizeMin = widget->GetMinimumResolvedArrangementSize();
		const auto widgetArrangementBoxMin = Box(GetArrangementPose(widget), widgetArrangementSizeMin);

		minimumSizeLength =
			max
			(
				minimumSizeLength,
				max
				(
					X(widgetArrangementSizeMin),
					max
					(
						Y(widgetArrangementSizeMin),
						Z(widgetArrangementSizeMin)
					)
				)
			);

		// TODO: Accumulate mSizeAllocations correctly even if Widget is not identity-oriented.

		if (widget->GetOrientation() == identity_quat<double>())
		{
			X(mSizeAllocations).Accumulate(X(widgetArrangementSizeMin));
			Y(mSizeAllocations).Accumulate(Y(widgetArrangementSizeMin));
			Z(mSizeAllocations).Accumulate(Z(widgetArrangementSizeMin));
		}

		for (const auto &corner : widgetArrangementBoxMin.GetCorners())
		{
			minX = min(minX, X(corner));
			maxX = max(maxX, X(corner));
			minY = min(minY, Y(corner));
			maxY = max(maxY, Y(corner));
			minZ = min(minZ, Z(corner));
			maxZ = max(maxZ, Z(corner));
		}
	}

	SetSizeConstraints
	(
		{ minimumSizeLength, minimumSizeLength, minimumSizeLength },
		{ 2*max(abs(minX), abs(maxX)), 2*max(abs(minY), abs(maxY)), 2*max(abs(minZ), abs(maxZ)) },
		{ infLength, infLength, infLength }
	);
}

void FreeformContainer::UpdateLayoutSizes()
{
}

void FreeformContainer::UpdateLayoutPlacements()
{
	UpdateLayout();
}

void FreeformContainer::UpdateLayout()
{
	const auto containerSize = GetSize();

	for (auto *const widget : GetWidgets())
	{
		const auto widgetArrangementSizeSemiresolved = widget->GetSemiresolvedArrangementSize();

		if (widget->GetOrientation() == identity_quat<double>())
		{
			SetArrangementSize
			(
				widget,
				widgetArrangementSizeSemiresolved.Resolve
				(
					containerSize,
					{
						X(mSizeAllocations).GetContainerRatio(X(containerSize)),
						Y(mSizeAllocations).GetContainerRatio(Y(containerSize)),
						Z(mSizeAllocations).GetContainerRatio(Z(containerSize))
					}
				)
			);
		}
		else
			SetArrangementSize(widget, widgetArrangementSizeSemiresolved.Resolve());

		ConstrainWidget(widget);
	}
}

void FreeformContainer::ConstrainWidget(Widget *widget)
{
	// HACK: Allow Widgets to maintain their pose even if container is no longer presented.
	if (!GetEffectiveIsPresented())
		return;

	constexpr auto zeroLength = Length::from_value(0);
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	const auto containerSize = GetSize();
	const auto containerHalfSize = containerSize/2;

	const auto minX = -X(containerHalfSize);
	const auto maxX = X(containerHalfSize);
	const auto minY = -Y(containerHalfSize);
	const auto maxY = Y(containerHalfSize);
	const auto minZ = -Z(containerHalfSize);
	const auto maxZ = Z(containerHalfSize);

	const auto &containerBox = Box(Pose(), containerSize);

	auto box = GetArrangementBox(widget);
	ConstrictDimensions(box);

	bool arrange = false;
	auto minXOff = infLength;
	auto minYOff = infLength;
	auto minZOff = infLength;
	auto maxXOff = -infLength;
	auto maxYOff = -infLength;
	auto maxZOff = -infLength;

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

		if (-minXOff + maxXOff > zeroLength)
			X(box.Pose.Position) = minXOff = maxXOff = zeroLength;
		else
		{
			minXOff = min(minXOff, zeroLength);
			maxXOff = max(maxXOff, zeroLength);
		}

		if (-minYOff + maxYOff > zeroLength)
			Y(box.Pose.Position) = minYOff = maxYOff = zeroLength;
		else
		{
			minYOff = min(minYOff, zeroLength);
			maxYOff = max(maxYOff, zeroLength);
		}

		if (-minZOff + maxZOff > zeroLength)
			Z(box.Pose.Position) = minZOff = maxZOff = zeroLength;
		{
			minZOff = min(minZOff, zeroLength);
			maxZOff = max(maxZOff, zeroLength);
		}

		X(box.Pose.Position) = clamp(X(box.Pose.Position) - minXOff - maxXOff, minX, maxX);
		Y(box.Pose.Position) = clamp(Y(box.Pose.Position) - minYOff - maxYOff, minY, maxY);
		Z(box.Pose.Position) = clamp(Z(box.Pose.Position) - minZOff - maxZOff, minZ, maxZ);

		SetArrangementPose(widget, box.Pose);
	}
}

void FreeformContainer::ConstrictDimensions(Geometry::Box &box) const
{
	const auto size = GetSize();

	if (!Y(mArrangeableDimensions) or !Z(mArrangeableDimensions))
		X(box.Pose.Orientation) = 0;
	if (!Z(mArrangeableDimensions) or !X(mArrangeableDimensions))
		Y(box.Pose.Orientation) = 0;
	if (!X(mArrangeableDimensions) or !Y(mArrangeableDimensions))
		Z(box.Pose.Orientation) = 0;

	if (mag(box.Pose.Orientation) == 0)
		box.Pose.Orientation = boost::qvm::identity_quat<double>();
	else
		normalize(box.Pose.Orientation);

	// TODO: Allow setting Gravity, don't just always assume LeftDownBack.
	if (!X(mArrangeableDimensions))
		X(box.Pose.Position) = -X(size)/2 + X(box.Size)/2;
	if (!Y(mArrangeableDimensions))
		Y(box.Pose.Position) = -Y(size)/2 + Y(box.Size)/2;
	if (!Z(mArrangeableDimensions))
		Z(box.Pose.Position) = -Z(size)/2 + Z(box.Size)/2;
}

Vec3<bool> FreeformContainer::GetArrangeableDimensions() const
{
	return mArrangeableDimensions;
}

void FreeformContainer::SetArrangeableDimensions(Vec3<bool> arrangeableDimensions)
{
	mArrangeableDimensions = arrangeableDimensions;

	for (auto widget : GetWidgets())
		ConstrainWidget(widget);
}
