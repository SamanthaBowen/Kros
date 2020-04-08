#include "GridContainer.hpp"

#include <stdexcept>
#include <Unicorn/Utils/finally.hpp>

#include "Unicorn/Xr/Sources/ThemeDefaultSource.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

inline GridContainer::WidgetInfo::WidgetInfo(const struct Placement &placement, const Layout::Alignment &alignment) :
	Placement(placement),
	Alignment(alignment)
{
}

inline GridContainer::SliceInfo::SliceInfo() :
	Expand(false),
	Thickness(Length::from_value(0)),
	ThicknessMin(Length::from_value(0)),
	ThicknessPreferred(Length::from_value(0))
{
}

inline void GridContainer::SliceInfo::ClearThickness()
{
	Thickness = Length::from_value(0);
	ThicknessMin = Length::from_value(0);
	ThicknessPreferred = Length::from_value(0);
}

inline void GridContainer::SliceInfo::UpdateThickness
(
	Length thickness, Length thicknessMin, Length thicknessPreferred, size_t span
)
{
	Thickness = max(Thickness, thickness/span);
	ThicknessMin = max(ThicknessMin, thicknessMin/span);
	ThicknessPreferred = max(ThicknessPreferred, thicknessPreferred/span);
}

GridContainer::GridContainer(utf8 name) :
	Container(move(name)),
	mGravity(Layout::Alignment::CenterCenter),
	mSlicesInvalidated(false),
	mSliceSizesInvalidated(false),
	mPlacementInvalidated(false),
	mAlteringSlices(false),
	mAlteringSliceSizes(false),
	mAlteringPlacement(false)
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
	InvalidatePlacement();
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
		AddWidgetInternal(widget);
		UpdateWidgetRules(widget);
	}

	if (widget)
	{
		mInfosByWidget.emplace
		(
			piecewise_construct,
			forward_as_tuple(widget),
			forward_as_tuple(Placement{{0, 0, 0}, {0, 0, 0}}, alignment)
		);
	}

	SetWidgetPlacement(widget, placement, false);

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
		throw logic_error("Internal Unicorn Error: Bad use of InsertGap.");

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
		throw logic_error("Internal Unicorn Error: Bad use of InsertGap.");
	if (axis1 == axis2)
		throw logic_error("Internal Unicorn Error: Bad use of InsertGap.");
	if (axis2 == axis0)
		throw logic_error("Internal Unicorn Error: Bad use of InsertGap.");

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
		throw logic_error("Internal Unicorn Error: Bad use of InsertGap.");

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
		throw logic_error("Internal Unicorn Error: Bad use of InsertGap.");
	if (aisleAxis == cellAxis)
		throw logic_error("Internal Unicorn Error: Bad use of InsertGap.");
	if (cellAxis == sliceAxis)
		throw logic_error("Internal Unicorn Error: Bad use of InsertGap.");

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

void GridContainer::UpdateLayoutImpl()
{
	if (mSlicesInvalidated)
		UpdateSlices();
	if (mSliceSizesInvalidated)
		UpdateSliceSizes();
	if (mPlacementInvalidated)
		UpdatePlacement();
}

void GridContainer::InvalidateSlices()
{
	mPlacementInvalidated = true;
	mSliceSizesInvalidated = true;
	mSlicesInvalidated = true;
	InvalidateLayout();
}

void GridContainer::InvalidateSliceSizes()
{
	mPlacementInvalidated = true;
	mSliceSizesInvalidated = true;
	InvalidateLayout();
}

void GridContainer::InvalidatePlacement()
{
	mPlacementInvalidated = true;
	InvalidateLayout();
}

void GridContainer::UpdateSlices()
{
	if (mAlteringSlices)
		return;

	mAlteringSlices = true;
	finally f([this](){ mAlteringSlices = false; });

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

void GridContainer::UpdateSliceSizes()
{
	if (mAlteringSliceSizes)
		return;

	mAlteringSliceSizes = true;
	finally f([this](){ mAlteringSliceSizes = false; });

	const auto flow = GetEffectiveFlow();
	const auto dirPs = flow.GetPrimaryAxis().GetPositiveUnitVec();
	const auto dirSs = flow.GetSecondaryAxis().GetPositiveUnitVec();
	const auto dirTs = flow.GetTertiaryAxis().GetPositiveUnitVec();
	
	const auto pCount = mSlicesPrimary.size();
	const auto sCount = mSlicesSecondary.size();
	const auto tCount = mSlicesTertiary.size();

	for (auto &slice : mSlicesPrimary)
		slice.ClearThickness();
	for (auto &slice : mSlicesSecondary)
		slice.ClearThickness();
	for (auto &slice : mSlicesTertiary)
		slice.ClearThickness();

	// For each primary slice.
	for (size_t p = 0; p < pCount; ++p)
	{
		// For each secondary slice.
		for (size_t s = 0; s < sCount; ++s)
		{
			// For each tertiary slice.
			for (size_t t = 0; t < tCount; ++t)
			{
				if (mWidgetsIndexed.count({p, s, t}))
				{
					const auto &widget = mWidgetsIndexed.at({p, s, t});
					auto &sliceP = mSlicesPrimary[p];
					auto &sliceS = mSlicesSecondary[s];
					auto &sliceT = mSlicesTertiary[t];

					// TODO: Replace this code.
					/*
					if (X(dirPs) && Y(dirSs) && Z(dirTs))
						SetAutoSizing(widget, {!sliceP.Expand, !sliceS.Expand, !sliceT.Expand});
					else if (Y(dirPs) && X(dirSs) && Z(dirTs))
						SetAutoSizing(widget, {!sliceS.Expand, !sliceP.Expand, !sliceT.Expand});
					else
						throw logic_error("Internal Unicorn Error: Non-Z Tertiary Flows not supported by Grid containers.");
					*/

					const auto widgetSize = GetArrangementSize(widget);
					const auto widgetSizeMin = GetMinimumArrangementSize(widget);
					//const auto widgetSizePrf = GetPreferredArrangementSize(widget);
					const auto &span = mInfosByWidget.at(widget).Placement.Span;

					// Avoid multi-counting by dividing by span.
					//sliceP.UpdateThickness(dot(dirPs, widgetSize), dot(dirPs, widgetSizeMin), dot(dirPs, widgetSizePrf), span[0]);
					//sliceS.UpdateThickness(dot(dirSs, widgetSize), dot(dirSs, widgetSizeMin), dot(dirSs, widgetSizePrf), span[1]);
					//sliceT.UpdateThickness(dot(dirTs, widgetSize), dot(dirTs, widgetSizeMin), dot(dirTs, widgetSizePrf), span[2]);
					sliceP.UpdateThickness(dot(dirPs, widgetSize), dot(dirPs, widgetSizeMin), dot(dirPs, widgetSize), span[0]);
					sliceS.UpdateThickness(dot(dirSs, widgetSize), dot(dirSs, widgetSizeMin), dot(dirSs, widgetSize), span[1]);
					sliceT.UpdateThickness(dot(dirTs, widgetSize), dot(dirTs, widgetSizeMin), dot(dirTs, widgetSize), span[2]);
				}
			}
		}
	}

	vec<Length, 3> sizeMinLogical { 0 * si::meters, 0 * si::meters, 0 * si::meters };
	vec<Length, 3> sizePrfLogical { 0 * si::meters, 0 * si::meters, 0 * si::meters };
	vec<Length, 3> gridSizeLogical { 0 * si::meters, 0 * si::meters, 0 * si::meters };

	size_t expandingPSlices = 0;
	size_t expandingSSlices = 0;
	size_t expandingTSlices = 0;

	for (auto &slice : mSlicesPrimary)
	{
		if (slice.Expand)
			++expandingPSlices;

		X(gridSizeLogical) += slice.Thickness;
		X(sizeMinLogical) += slice.ThicknessMin;
		X(sizePrfLogical) += slice.ThicknessPreferred;
		// TODO: X(sizeMaxLogical) += slice.ThicknessMax;
	}
	for (auto &slice : mSlicesSecondary)
	{
		if (slice.Expand)
			++expandingSSlices;

		Y(gridSizeLogical) += slice.Thickness;
		Y(sizeMinLogical) += slice.ThicknessMin;
		Y(sizePrfLogical) += slice.ThicknessPreferred;
		// TODO: Y(sizeMaxLogical) += slice.ThicknessMax;
	}
	for (auto &slice : mSlicesTertiary)
	{
		if (slice.Expand)
			++expandingTSlices;

		Z(gridSizeLogical) += slice.Thickness;
		Z(sizeMinLogical) += slice.ThicknessMin;
		Z(sizePrfLogical) += slice.ThicknessPreferred;
		// TODO: Z(sizeMaxLogical) += slice.ThicknessMax;
	}

	const auto size = GetSize();
	const auto excessDividedLogical =
		cwise_product(size - gridSizeLogical, vec<double, 3>{ 1.0/expandingPSlices, 1.0/expandingSSlices, 1.0/expandingTSlices });

	for (auto &slice : mSlicesPrimary)
	{
		if (slice.Expand)
			slice.Thickness += X(excessDividedLogical);
	}
	for (auto &slice : mSlicesSecondary)
	{
		if (slice.Expand)
			slice.Thickness += Y(excessDividedLogical);
	}
	for (auto &slice : mSlicesTertiary)
	{
		if (slice.Expand)
			slice.Thickness += Z(excessDividedLogical);
	}

	SetMinimumSize(dirPs*X(sizeMinLogical) + dirSs*Y(sizeMinLogical) + dirTs*Z(sizeMinLogical));
	SetPreferredSize(dirPs*X(sizePrfLogical) + dirSs*Y(sizePrfLogical) + dirTs*Z(sizePrfLogical));

	mSliceSizesInvalidated = false;
	//InvalidatePlacement();
}

void GridContainer::UpdatePlacement()
{
	if (mAlteringPlacement)
		return;

	mAlteringPlacement = true;
	finally f([this](){ mAlteringPlacement = false; });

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

	for (const auto &infoByWidget : mInfosByWidget)
	{
		const auto &widget = infoByWidget.first;
		const auto &info = infoByWidget.second;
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

		// TODO: Respect widget's IsAutoSized.
		//SetArrangementSize(widget, cellSize);
		UpdateWidgetSize(widget);

		const auto cellAlignmentXyz = mInfosByWidget.at(widget).Alignment.GetXYZ(flow);
		widgetOffset += cwise_product(cellSize - widget->GetSize(), cellAlignmentXyz)/2;

		SetArrangementPose(widget, Pose(widgetOffset));
	}

	mPlacementInvalidated = false;
	mAlteringPlacement = false;
}

void GridContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	if (oldSize != newSize)
		InvalidatePlacement();
}

void GridContainer::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	InvalidateSliceSizes();
}

void GridContainer::HandleArrangementBoxChanged(Widget *widget, const Box &oldBox, const Box &newBox)
{
	if (oldBox.Pose != newBox.Pose)
	{
		if (GetCompartment(widget)->GetGrabbed())
			InvalidatePlacement();
	}

	if (oldBox.Size != newBox.Size)
		InvalidateSliceSizes();
}

void GridContainer::HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldArrangementSizeConstraints, const SizeConstraints &newArrangementSizeConstraints)
{
	UpdateWidgetSize(widget);
}

void GridContainer::HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	// TODO: if (!newIsAutoSized)
	// TODO:	SetWidgetSizeMode(widget, SizeMode::Manual);

	UpdateWidgetSize(widget);
}

void GridContainer::HandleWidgetReleased(Widget *widget)
{
	InvalidatePlacement();
}

void GridContainer::UpdateWidgetRules(Widget *widget)
{
	SetWidgetProgrammerMovable(widget, false);
	SetWidgetUserMovable(widget, false);
	SetWidgetProgrammerResizableDimensions(widget, false, false, false);
	SetWidgetUserResizableDimensions(widget, false, false, false);
}

void GridContainer::UpdateWidgetSize(Widget *widget)
{
	// TODO: Use GridContainer's Size Mode.

	if (widget->GetIsAutoSized())
		SetArrangementSize(widget, GetPreferredArrangementSize(widget));
}
