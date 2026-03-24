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

#include "GridContainer.hpp"

#include <stdexcept>
#include <Kros/Utils/finally.hpp>

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Containers::detail;

inline GridContainer::WidgetInfo::WidgetInfo(const struct Placement &placement, const Layout::Alignment &alignment) :
	Placement(placement),
	Alignment(alignment)
{
}

inline GridContainer::SliceInfo::SliceInfo() :
	Thickness(Length::from_value(0)),
	ThicknessMin(Length::from_value(0)),
	ThicknessPreferred(Length::from_value(0))
{
}

inline void GridContainer::SliceInfo::ResetConstraints()
{
	ThicknessMin = Length::from_value(0);
	ThicknessPreferred = Length::from_value(0);
	SizeAllocation.Reset();
}

inline void GridContainer::SliceInfo::ResetSize()
{
	Thickness = Length::from_value(0);
}

inline void GridContainer::SliceInfo::AccumulateConstraints
(
	Styling::Axis axis, const Widget *widget, size_t span
)
{
	const auto arrangementSizeMin = widget->GetMinimumResolvedArrangementSize();
	const auto arrangementSizePreferred = widget->GetPreferredResolvedArrangementSize();
	const auto arrangementSizeSemiresolved = widget->GetSemiresolvedArrangementSize();

	ThicknessMin = max(ThicknessMin, axis(arrangementSizeMin)/span);
	ThicknessPreferred = max(ThicknessPreferred, axis(arrangementSizePreferred)/span);
	SizeAllocation.Accumulate(axis(arrangementSizeSemiresolved));
}

inline void GridContainer::SliceInfo::AccumulateSize(Length thickness, size_t span)
{
	Thickness = max(Thickness, thickness/span);
}

GridContainer::GridContainer(utf8 name) :
	SimpleContainer(move(name)),
	mGravity(Layout::Alignment::CenterCenter),
	mSlicesInvalidated(false),
	mSliceSizesInvalidated(false)
{
}

GridContainer::~GridContainer()
{
}

Layout::Alignment GridContainer::GetGravity() const
{
	return mGravity;
}

void GridContainer::SetGravity(Layout::Alignment gravity)
{
	mGravity = gravity;
	InvalidateLayoutPlacements();
}

Widget *GridContainer::GetWidget(const array<size_t, 3> &index)
{
	if (mWidgetsIndexed.count(index) > 0)
		return mWidgetsIndexed.at(index);
	else
		return nullptr;
}

void GridContainer::AddWidgetImpl(Widget *widget, const Placement &placement, Layout::Alignment alignment)
{
	if ((placement.Span[0] <= 0) || (placement.Span[1] <= 0) || (placement.Span[2] <= 0))
		throw logic_error("Widget placement in Grid must have non-zero span.");

	// We do the basic adding to the container before grid specialized stuff.
	// This is important because grid's own event handlers can cause an exception.

	if (widget)
	{
		// TODO: Displace other widgets and immediately set placement.
		mInfosByWidget.emplace
		(
			piecewise_construct,
			forward_as_tuple(widget),
			forward_as_tuple(Placement{ {0, 0, 0}, {0, 0, 0} }, alignment)
		);
	}

	UpdateSlices();

	if (widget)
	{
		AddWidgetInternal(widget);
		UpdateWidgetRules(widget);
	}

	SetWidgetPlacement(widget, placement, false);
	UpdateSlices();

	InvalidateSlices();
}

void GridContainer::RemoveWidget(Widget *widget)
{
	RemoveWidgetImpl(widget, true);
}

void GridContainer::SetWidgetPlacement(Widget *widget, const Placement &placement, bool updateLayout)
{
	if ((placement.Span[0] <= 0) || (placement.Span[1] <= 0) || (placement.Span[2] <= 0))
		throw logic_error("Widget placement in Grid must have non-zero span.");

	if (mInfosByWidget.count(widget))
	{
		auto oldSpace = mInfosByWidget.at(widget).Placement;

		auto pBegin = oldSpace.Index[0];
		auto pEnd = pBegin + oldSpace.Span[0];
		auto sBegin = oldSpace.Index[1];
		auto sEnd = sBegin + oldSpace.Span[1];
		auto tBegin = oldSpace.Index[2];
		auto tEnd = tBegin + oldSpace.Span[2];

		for (size_t p = pBegin; p < pEnd; ++p)
		{
			for (size_t s = sBegin; s < sEnd; ++s)
			{
				for (size_t t = tBegin; t < tEnd; ++t)
					mWidgetsIndexed.erase({p, s, t});
			}
		}
	}

	if (widget)
		mInfosByWidget.at(widget).Placement = placement;

	{
		auto pBegin = placement.Index[0];
		auto pEnd = pBegin + placement.Span[0];
		auto sBegin = placement.Index[1];
		auto sEnd = sBegin + placement.Span[1];
		auto tBegin = placement.Index[2];
		auto tEnd = tBegin + placement.Span[2];

		for (size_t p = pBegin; p < pEnd; ++p)
		{
			for (size_t s = sBegin; s < sEnd; ++s)
			{
				for (size_t t = tBegin; t < tEnd; ++t)
				{
					if (mWidgetsIndexed.count({p, s, t}))
						RemoveWidgetImpl(mWidgetsIndexed.at({p, s, t}), updateLayout);

					if (widget)
						mWidgetsIndexed.emplace(array<size_t, 3>{p, s, t}, widget);
				}
			}
		}
	}
}

void GridContainer::InsertGap(Axis axis, ssize_t i)
{
	// This function should work on empty grid without skipping, but let's skip anyway.
	if (mInfosByWidget.size() <= 0)
		return;

	size_t vecX, vecY, vecZ;

	switch (axis)
	{
		case Axis::Primary:
			vecX = 0;
			vecY = 1;
			vecZ = 2;
			break;
		case Axis::Secondary:
			vecX = 1;
			vecY = 2;
			vecZ = 0;
			break;
		case Axis::Tertiary:
			vecX = 2;
			vecY = 0;
			vecZ = 1;
			break;
	}

	const array<size_t, 3> gridSizeOld { mSlicesPrimary.size(), mSlicesSecondary.size(), mSlicesTertiary.size() };

	for (ssize_t x = gridSizeOld[vecX] - 1; i <= x; --x)
	{
		for (size_t y = 0; y < gridSizeOld[vecY]; ++y)
		{
			for (size_t z = 0; z < gridSizeOld[vecZ]; ++z)
			{
				array<size_t, 3> widgetIndexOld;
				widgetIndexOld[vecX] = x;
				widgetIndexOld[vecY] = y;
				widgetIndexOld[vecZ] = z;

				if (mWidgetsIndexed.count(widgetIndexOld) > 0)
				{
					const auto widget = mWidgetsIndexed.at(widgetIndexOld);
					auto placement = mInfosByWidget.at(widget).Placement;
					++placement.Index[vecX];
					SetWidgetPlacement(widget, placement, false);
				}
			}
		}
	}

	InvalidateSlices();
}

void GridContainer::InsertGap(Axis axis0, size_t i0, Axis axis1, ssize_t i1)
{
	if (axis0 == axis1)
		throw logic_error("Internal Kros Error: Bad use of InsertGap.");

	// This function should work on empty grid without skipping, but let's skip anyway.
	if (mInfosByWidget.size() <= 0)
		return;

	size_t vecX, vecY, vecZ;

	switch (axis0)
	{
		case Axis::Primary:
			vecX = 0;
			break;
		case Axis::Secondary:
			vecX = 1;
			break;
		case Axis::Tertiary:
			vecX = 2;
			break;
	}

	switch (axis1)
	{
		case Axis::Primary:
			vecY = 0;
			if (vecX == 2)
				vecZ = 1;
			else
				vecZ = 2;
			break;
		case Axis::Secondary:
			vecY = 1;
			if (vecX == 0)
				vecZ = 2;
			else
				vecZ = 0;
			break;
		case Axis::Tertiary:
			vecY = 2;
			if (vecX == 1)
				vecZ = 0;
			else
				vecZ = 1;
			break;
	}

	const auto x = i0;
	const array<size_t, 3> gridSizeOld { mSlicesPrimary.size(), mSlicesSecondary.size(), mSlicesTertiary.size() };

	for (ssize_t y = gridSizeOld[vecY] - 1; i1 <= y; --y)
	{
		for (size_t z = 0; z < gridSizeOld[vecZ]; ++z)
		{
			array<size_t, 3> widgetIndexOld;
			widgetIndexOld[vecX] = x;
			widgetIndexOld[vecY] = y;
			widgetIndexOld[vecZ] = z;

			if (mWidgetsIndexed.count(widgetIndexOld) > 0)
			{
				const auto widget = mWidgetsIndexed.at(widgetIndexOld);
				auto placement = mInfosByWidget.at(widget).Placement;
				++placement.Index[vecY];
				SetWidgetPlacement(widget, placement, false);
			}
		}
	}

	InvalidateSlices();
}

void GridContainer::InsertGap(Axis axis0, size_t i0, Axis axis1, size_t i1, Axis axis2, ssize_t i2)
{
	if (axis0 == axis1)
		throw logic_error("Internal Kros Error: Bad use of InsertGap.");
	if (axis1 == axis2)
		throw logic_error("Internal Kros Error: Bad use of InsertGap.");
	if (axis2 == axis0)
		throw logic_error("Internal Kros Error: Bad use of InsertGap.");

	// This function should work on empty grid without skipping, but let's skip anyway.
	if (mInfosByWidget.size() <= 0)
		return;

	size_t vecX, vecY, vecZ;

	switch (axis0)
	{
		case Axis::Primary:
			vecX = 0;
			break;
		case Axis::Secondary:
			vecX = 1;
			break;
		case Axis::Tertiary:
			vecX = 2;
			break;
	}

	switch (axis1)
	{
		case Axis::Primary:
			vecY = 0;
			break;
		case Axis::Secondary:
			vecY = 1;
			break;
		case Axis::Tertiary:
			vecY = 2;
			break;
	}

	switch (axis2)
	{
		case Axis::Primary:
			vecZ = 0;
			break;
		case Axis::Secondary:
			vecZ = 1;
			break;
		case Axis::Tertiary:
			vecZ = 2;
			break;
	}

	const auto x = i0;
	const auto y = i1;
	const array<size_t, 3> gridSizeOld { mSlicesPrimary.size(), mSlicesSecondary.size(), mSlicesTertiary.size() };

	for (ssize_t z = gridSizeOld[vecZ] - 1; i2 <= z; --z)
	{
		array<size_t, 3> widgetIndexOld;
		widgetIndexOld[vecX] = x;
		widgetIndexOld[vecY] = y;
		widgetIndexOld[vecZ] = z;

		if (mWidgetsIndexed.count(widgetIndexOld) > 0)
		{
			const auto widget = mWidgetsIndexed.at(widgetIndexOld);
			auto placement = mInfosByWidget.at(widget).Placement;
			++placement.Index[vecZ];
			SetWidgetPlacement(widget, placement, false);
		}
	}

	InvalidateSlices();
}

void GridContainer::RemoveSlice(Axis axis, size_t i)
{
	// This function should work on empty grid without skipping, but let's skip anyway.
	if (mInfosByWidget.size() <= 0)
		return;

	size_t vecX, vecY, vecZ;

	switch (axis)
	{
		case Axis::Primary:
			vecX = 0;
			vecY = 1;
			vecZ = 2;
			break;
		case Axis::Secondary:
			vecX = 1;
			vecY = 2;
			vecZ = 0;
			break;
		case Axis::Tertiary:
			vecX = 2;
			vecY = 0;
			vecZ = 1;
			break;
	}

	const array<size_t, 3> gridSizeOld { mSlicesPrimary.size(), mSlicesSecondary.size(), mSlicesTertiary.size() };

	for (size_t y = 0; y < gridSizeOld[vecY]; ++y)
	{
		for (size_t z = 0; z < gridSizeOld[vecZ]; ++z)
		{
			array<size_t, 3> widgetIndexDeleted;
			widgetIndexDeleted[vecX] = i;
			widgetIndexDeleted[vecY] = y;
			widgetIndexDeleted[vecZ] = z;

			if (mWidgetsIndexed.count(widgetIndexDeleted) > 0)
				RemoveWidgetImpl(mWidgetsIndexed.at(widgetIndexDeleted), false);

			for (size_t x = i + 1; x < gridSizeOld[vecX]; ++x)
			{
				array<size_t, 3> widgetIndexOld;
				widgetIndexOld[vecX] = x;
				widgetIndexOld[vecY] = y;
				widgetIndexOld[vecZ] = z;

				if (mWidgetsIndexed.count(widgetIndexOld) > 0)
				{
					const auto widget = mWidgetsIndexed.at(widgetIndexOld);
					auto placement = mInfosByWidget.at(widget).Placement;
					--placement.Index[vecX];
					SetWidgetPlacement(widget, placement, false);
				}
			}
		}
	}

	InvalidateSlices();
}

void GridContainer::RemoveAisle(Axis sliceAxis, size_t sliceI, Axis aisleAxis, size_t aisleI)
{
	if (sliceAxis == aisleAxis)
		throw logic_error("Internal Kros Error: Bad use of InsertGap.");

	// This function should work on empty grid without skipping, but let's skip anyway.
	if (mInfosByWidget.size() <= 0)
		return;

	size_t vecX, vecY, vecZ;

	switch (sliceAxis)
	{
		case Axis::Primary:
			vecX = 0;
			break;
		case Axis::Secondary:
			vecX = 1;
			break;
		case Axis::Tertiary:
			vecX = 2;
			break;
	}

	switch (aisleAxis)
	{
		case Axis::Primary:
			vecY = 0;
			if (vecX == 2)
				vecZ = 1;
			else
				vecZ = 2;
			break;
		case Axis::Secondary:
			vecY = 1;
			if (vecX == 0)
				vecZ = 2;
			else
				vecZ = 0;
			break;
		case Axis::Tertiary:
			vecY = 2;
			if (vecX == 1)
				vecZ = 0;
			else
				vecZ = 1;
			break;
	}

	const auto x = sliceI;
	const array<size_t, 3> gridSizeOld { mSlicesPrimary.size(), mSlicesSecondary.size(), mSlicesTertiary.size() };

	for (size_t z = 0; z < gridSizeOld[vecZ]; ++z)
	{
		array<size_t, 3> widgetIndexDeleted;
		widgetIndexDeleted[vecX] = x;
		widgetIndexDeleted[vecY] = aisleI;
		widgetIndexDeleted[vecZ] = z;

		if (mWidgetsIndexed.count(widgetIndexDeleted) > 0)
			RemoveWidgetImpl(mWidgetsIndexed.at(widgetIndexDeleted), false);

		for (size_t y = aisleI + 1; y < gridSizeOld[vecY]; ++y)
		{
			array<size_t, 3> widgetIndexOld;
			widgetIndexOld[vecX] = x;
			widgetIndexOld[vecY] = y;
			widgetIndexOld[vecZ] = z;

			if (mWidgetsIndexed.count(widgetIndexOld) > 0)
			{
				const auto widget = mWidgetsIndexed.at(widgetIndexOld);
				auto placement = mInfosByWidget.at(widget).Placement;
				--placement.Index[vecY];
				SetWidgetPlacement(widget, placement, false);
			}
		}
	}

	InvalidateSlices();
}

void GridContainer::RemoveCell(Axis sliceAxis, size_t sliceI, Axis aisleAxis, size_t aisleI, Axis cellAxis, size_t cellI)
{
	if (sliceAxis == aisleAxis)
		throw logic_error("Internal Kros Error: Bad use of InsertGap.");
	if (aisleAxis == cellAxis)
		throw logic_error("Internal Kros Error: Bad use of InsertGap.");
	if (cellAxis == sliceAxis)
		throw logic_error("Internal Kros Error: Bad use of InsertGap.");

	// This function should work on empty grid without skipping, but let's skip anyway.
	if (mInfosByWidget.size() <= 0)
		return;

	size_t vecX, vecY, vecZ;

	switch (sliceAxis)
	{
		case Axis::Primary:
			vecX = 0;
			break;
		case Axis::Secondary:
			vecX = 1;
			break;
		case Axis::Tertiary:
			vecX = 2;
			break;
	}

	switch (aisleAxis)
	{
		case Axis::Primary:
			vecY = 0;
			break;
		case Axis::Secondary:
			vecY = 1;
			break;
		case Axis::Tertiary:
			vecY = 2;
			break;
	}

	switch (cellAxis)
	{
		case Axis::Primary:
			vecZ = 0;
			break;
		case Axis::Secondary:
			vecZ = 1;
			break;
		case Axis::Tertiary:
			vecZ = 2;
			break;
	}

	const auto x = sliceI;
	const auto y = aisleI;
	const array<size_t, 3> gridSizeOld { mSlicesPrimary.size(), mSlicesSecondary.size(), mSlicesTertiary.size() };

	array<size_t, 3> widgetIndexDeleted;
	widgetIndexDeleted[vecX] = x;
	widgetIndexDeleted[vecY] = y;
	widgetIndexDeleted[vecZ] = cellI;

	if (mWidgetsIndexed.count(widgetIndexDeleted) > 0)
		RemoveWidgetImpl(mWidgetsIndexed.at(widgetIndexDeleted), false);

	for (size_t z = cellI + 1; z < gridSizeOld[vecZ]; ++z)
	{
		array<size_t, 3> widgetIndexOld;
		widgetIndexOld[vecX] = x;
		widgetIndexOld[vecY] = y;
		widgetIndexOld[vecZ] = z;

		if (mWidgetsIndexed.count(widgetIndexOld) > 0)
		{
			const auto widget = mWidgetsIndexed.at(widgetIndexOld);
			auto placement = mInfosByWidget.at(widget).Placement;
			--placement.Index[vecZ];
			SetWidgetPlacement(widget, placement, false);
		}
	}

	InvalidateSlices();
}

void GridContainer::RemoveWidgetImpl(Widget *widget, bool updateLayout)
{
	if (mInfosByWidget.count(widget))
	{
		auto placement = mInfosByWidget.at(widget).Placement;

		auto pBegin = placement.Index[0];
		auto pEnd = pBegin + placement.Span[0];
		auto sBegin = placement.Index[1];
		auto sEnd = sBegin + placement.Span[1];
		auto tBegin = placement.Index[2];
		auto tEnd = tBegin + placement.Span[2];

		for (size_t p = pBegin; p < pEnd; ++p)
		{
			for (size_t s = sBegin; s < sEnd; ++s)
			{
				for (size_t t = tBegin; t < tEnd; ++t)
					mWidgetsIndexed.erase({p, s, t});
			}
		}

		mInfosByWidget.erase(widget);
		RemoveWidgetInternal(widget);

		// TODO: Maybe we can remove the "updateLayout" parameter and just have the caller FreezeLayout and UnfreezeLayout.
		if (updateLayout)
			InvalidateSlices();
	}
}

void GridContainer::InvalidateSlices()
{
	mSliceSizesInvalidated = true;
	mSlicesInvalidated = true;
	InvalidateLayoutPlacements();
}

void GridContainer::InvalidateSliceSizes()
{
	mSliceSizesInvalidated = true;
	InvalidateLayoutPlacements();
}

void GridContainer::UpdateSlices()
{
	size_t pCount = 0, sCount = 0, tCount = 0;
	for (const auto &infoByWidget : mInfosByWidget)
	{
		const auto &placement = infoByWidget.second.Placement;

		pCount = max(pCount, placement.Index[0] + placement.Span[0]);
		sCount = max(sCount, placement.Index[1] + placement.Span[1]);
		tCount = max(tCount, placement.Index[2] + placement.Span[2]);
	}

	mSlicesPrimary.clear();
	mSlicesSecondary.clear();
	mSlicesTertiary.clear();
	mSlicesPrimary.resize(pCount);
	mSlicesSecondary.resize(sCount);
	mSlicesTertiary.resize(tCount);

	mSlicesInvalidated = false;
	//InvalidateSliceSizes();
}

namespace
{
	template <typename L, typename R>
	inline vec<decltype(declval<L>() * declval<R>()), 3> cwise_product(const vec<L, 3> &a, const vec<R, 3> &b)
	{
		return { X(a) * X(b), Y(a) * Y(b), Z(a) * Z(b) };
	}
}

void GridContainer::UpdateLayoutPlacements()
{
	const auto flow = GetEffectiveFlow();
	const auto dirP = flow.GetPrimaryDirection().GetUnitVec();
	const auto dirS = flow.GetSecondaryDirection().GetUnitVec();
	const auto dirT = flow.GetTertiaryDirection().GetUnitVec();
	const auto dirPs = flow.GetPrimaryAxis().GetPositiveUnitVec();
	const auto dirSs = flow.GetSecondaryAxis().GetPositiveUnitVec();
	const auto dirTs = flow.GetTertiaryAxis().GetPositiveUnitVec();

	const auto gravityXyz = GetGravity().GetXYZ(flow);
	const auto size = GetSize();

	vec<Length, 3> gridSizeLogical = zero_vec<Length, 3>();

	for (size_t p = 0; p < mSlicesPrimary.size(); ++p)
		X(gridSizeLogical) += mSlicesPrimary[p].Thickness;
	for (size_t s = 0; s < mSlicesSecondary.size(); ++s)
		Y(gridSizeLogical) += mSlicesSecondary[s].Thickness;
	for (size_t t = 0; t < mSlicesTertiary.size(); ++t)
		Z(gridSizeLogical) += mSlicesTertiary[t].Thickness;

	const auto gridSize =
		dirPs*X(gridSizeLogical) +
		dirSs*Y(gridSizeLogical) +
		dirTs*Z(gridSizeLogical);

	const auto gridOffset =
		(cwise_product(size - gridSize, gravityXyz) - cwise_product(gridSize, dirP + dirS + dirT))/2;

	for (const auto widget : GetWidgets())
	{
		const auto &info = mInfosByWidget.at(widget);
		const auto &placement = info.Placement;
		vec<Length, 3> cellSizeLogical = zero_vec<Length, 3>();
		vec<Length, 3> widgetOffsetLogical = zero_vec<Length, 3>();

		// HACK: When UpdatePlacement gets called before UpdateLayout, slices may be missing. Return early if so.
		if (mSlicesPrimary.size() < placement.Index[0] + placement.Span[0])
			return;
		if (mSlicesSecondary.size() < placement.Index[1] + placement.Span[1])
			return;
		if (mSlicesTertiary.size() < placement.Index[2] + placement.Span[2])
			return;

		for (size_t p = 0; p < placement.Index[0]; ++p)
			X(widgetOffsetLogical) += mSlicesPrimary[p].Thickness;
		for (size_t p = placement.Index[0]; p < placement.Index[0] + placement.Span[0]; ++p)
			X(cellSizeLogical) += mSlicesPrimary[p].Thickness;
		for (size_t s = 0; s < placement.Index[1]; ++s)
			Y(widgetOffsetLogical) += mSlicesSecondary[s].Thickness;
		for (size_t s = placement.Index[1]; s < placement.Index[1] + placement.Span[1]; ++s)
			Y(cellSizeLogical) += mSlicesSecondary[s].Thickness;
		for (size_t t = 0; t < placement.Index[2]; ++t)
			Z(widgetOffsetLogical) += mSlicesTertiary[t].Thickness;
		for (size_t t = placement.Index[2]; t < placement.Index[2] + placement.Span[2]; ++t)
			Z(cellSizeLogical) += mSlicesTertiary[t].Thickness;

		widgetOffsetLogical += cellSizeLogical/2;

		const auto cellSize =
			dirPs*X(cellSizeLogical) +
			dirSs*Y(cellSizeLogical) +
			dirTs*Z(cellSizeLogical);

		vec<Length, 3> widgetOffset =
			dirP*X(widgetOffsetLogical) +
			dirS*Y(widgetOffsetLogical) +
			dirT*Z(widgetOffsetLogical);

		widgetOffset += gridOffset;

		UpdateLayoutSizes();

		const auto cellAlignment = mInfosByWidget.at(widget).Alignment;
		widgetOffset += cwise_product(cellSize - widget->GetSize(), cellAlignment.GetXYZ(flow))/2;

		SetArrangementPose(widget, Pose(widgetOffset));
	}
}

void GridContainer::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	InvalidateSliceSizes();
}

void GridContainer::HandleArrangementBoxChanged(Widget *widget, const Box &oldBox, const Box &newBox)
{
	if (oldBox.Pose != newBox.Pose)
	{
		if (widget->GetIsBeingDragged())
			InvalidateLayoutPlacements();
	}

	if (oldBox.Size != newBox.Size)
		InvalidateSliceSizes();
}

void GridContainer::HandleWidgetReleased(Widget *widget)
{
	InvalidateLayoutPlacements();
}

void GridContainer::UpdateWidgetRules(Widget *widget)
{
	SetWidgetProgrammerMovable(widget, false);
	SetWidgetUserMovable(widget, false);
}

void GridContainer::UpdateLayoutWidgetConstraints(const Widget *widget)
{
	const auto &placement = mInfosByWidget.at(widget).Placement;

	for (size_t p = placement.Index[0]; p < placement.Index[0] + placement.Span[0]; ++p)
		UpdateSliceLayoutConstraints(LogicalAxis::Primary, p);

	for (size_t s = placement.Index[1]; s < placement.Index[1] + placement.Span[1]; ++s)
		UpdateSliceLayoutConstraints(LogicalAxis::Secondary, s);

	for (size_t t = placement.Index[2]; t < placement.Index[2] + placement.Span[2]; ++t)
		UpdateSliceLayoutConstraints(LogicalAxis::Tertiary, t);
}

void GridContainer::UpdateSliceLayoutConstraints(LogicalAxis axis, size_t sliceIndex)
{
	SliceInfo *slice = nullptr;
	size_t iCount = 0;
	size_t jCount = 0;
	const auto physicalAxis = axis.Compute(GetEffectiveFlow().Orientation);

	switch (axis)
	{
		case LogicalAxis::Primary:
			slice = &mSlicesPrimary.at(sliceIndex);
			iCount = mSlicesSecondary.size();
			jCount = mSlicesTertiary.size();
			break;
		case LogicalAxis::Secondary:
			slice = &mSlicesSecondary.at(sliceIndex);
			iCount = mSlicesTertiary.size();
			jCount = mSlicesPrimary.size();
			break;
		case LogicalAxis::Tertiary:
			slice = &mSlicesTertiary.at(sliceIndex);
			iCount = mSlicesPrimary.size();
			jCount = mSlicesSecondary.size();
			break;
	}

	slice->ResetConstraints();

	for (size_t i = 0; i < iCount; ++i)
	{
		for (size_t j = 0; j < jCount; ++j)
		{
			Widget *widget = nullptr;
			
			switch (axis)
			{
				case LogicalAxis::Primary:
					if (mWidgetsIndexed.count({ sliceIndex, i, j }))
						widget = mWidgetsIndexed.at({ sliceIndex, i, j });
					break;
				case LogicalAxis::Secondary:
					if (mWidgetsIndexed.count({ j, sliceIndex, i }))
						widget = mWidgetsIndexed.at({ j, sliceIndex, i });
					break;
				case LogicalAxis::Tertiary:
					if (mWidgetsIndexed.count({ i, j, sliceIndex }))
						widget = mWidgetsIndexed.at({ i, j, sliceIndex });
					break;
			}

			if (widget)
			{
				const size_t span = mInfosByWidget.at(widget).Placement.Span.at(size_t(axis));
				slice->AccumulateConstraints(physicalAxis, widget, span);
			}
		}
	}
}

void GridContainer::UpdateLayoutTotalConstraints()
{
	constexpr auto zeroLength = Length::from_value(0);
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	vec<Length, 3> sizeMin = { zeroLength, zeroLength, zeroLength };
	vec<Length, 3> sizePreferred = { zeroLength, zeroLength, zeroLength };

	const auto &flow = GetEffectiveFlow();
	const auto primaryAxis = flow.GetPrimaryAxis();
	const auto secondaryAxis = flow.GetSecondaryAxis();
	const auto tertiaryAxis = flow.GetTertiaryAxis();

	for (const auto &slice : mSlicesPrimary)
	{
		primaryAxis(sizeMin) += slice.ThicknessMin;
		primaryAxis(sizePreferred) += slice.ThicknessPreferred;
	}

	for (const auto &slice : mSlicesSecondary)
	{
		secondaryAxis(sizeMin) += slice.ThicknessMin;
		secondaryAxis(sizePreferred) += slice.ThicknessPreferred;
	}

	for (const auto &slice : mSlicesTertiary)
	{
		tertiaryAxis(sizeMin) += slice.ThicknessMin;
		tertiaryAxis(sizePreferred) += slice.ThicknessPreferred;
	}

	SetSizeConstraints(sizeMin, sizePreferred, { infLength, infLength, infLength });
}

void GridContainer::UpdateLayoutSizes()
{
	const auto containerSize = GetSize();

	vec<double, 3> containerRatios = { 1, 1, 1 };

	const auto flow = GetEffectiveFlow();
	const auto primaryAxis = flow.GetPrimaryAxis();
	const auto secondaryAxis = flow.GetSecondaryAxis();
	const auto tertiaryAxis = flow.GetTertiaryAxis();

	for (auto &slice : mSlicesPrimary)
	{
		slice.ResetSize();
		primaryAxis(containerRatios) += slice.SizeAllocation.GetContainerRatio(primaryAxis(containerSize));
	}

	for (auto &slice : mSlicesSecondary)
	{
		slice.ResetSize();
		secondaryAxis(containerRatios) += slice.SizeAllocation.GetContainerRatio(secondaryAxis(containerSize));
	}

	for (auto &slice : mSlicesTertiary)
	{
		slice.ResetSize();
		tertiaryAxis(containerRatios) += slice.SizeAllocation.GetContainerRatio(tertiaryAxis(containerSize));
	}

	for (auto *const widget : GetWidgets())
	{
		const auto widgetArrangementSize = widget->GetSemiresolvedArrangementSize().Resolve(containerSize, containerRatios);

		SetArrangementSize(widget, widgetArrangementSize);

		const auto placement = mInfosByWidget.at(widget).Placement;

		const auto pBegin = placement.Index[0];
		const auto spanP = placement.Span[0];
		for (size_t p = pBegin; p < pBegin + spanP; ++p)
			mSlicesPrimary.at(p).AccumulateSize(primaryAxis(widgetArrangementSize), spanP);

		const auto sBegin = placement.Index[1];
		const auto spanS = placement.Span[1];
		for (size_t s = sBegin; s < sBegin + spanS; ++s)
			mSlicesSecondary.at(s).AccumulateSize(secondaryAxis(widgetArrangementSize), spanS);
		
		const auto tBegin = placement.Index[2];
		const auto spanT = placement.Span[2];
		for (size_t t = tBegin; t < tBegin + spanT; ++t)
			mSlicesTertiary.at(t).AccumulateSize(tertiaryAxis(widgetArrangementSize), spanT);
	}

	// TODO: Size Container Ratio vs Cell Ratio?
}
