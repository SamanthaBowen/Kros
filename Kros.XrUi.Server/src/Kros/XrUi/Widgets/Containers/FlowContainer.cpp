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

#include "FlowContainer.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Text;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;

FlowContainer::WidgetInfo::WidgetInfo(size_t index, const GravitySpec &gravity) :
	Index(index),
	Gravity(gravity)
{
}

FlowContainer::FlowContainer(GravitySpec gravity) :
	FlowContainer("Untitled Flow Container", gravity)
{
}

FlowContainer::FlowContainer(utf8 name, GravitySpec gravity) :
	Container(move(name)),
	mGravitySpecified(gravity)
{
}

FlowContainer::~FlowContainer()
{
}

GravitySpec FlowContainer::GetSpecifiedGravity() const
{
	return mGravitySpecified;
}

void FlowContainer::SetSpecifiedGravity(GravitySpec gravity)
{
	mGravitySpecified = gravity;
	InvalidateLayoutPlacements();
	// TODO: OnEffectiveGravityChanged
}

Gravity FlowContainer::GetEffectiveGravity() const
{
	return mGravitySpecified.Compute(GetEffectiveFlow());
}

void FlowContainer::AddWidgetImpl(Widget *widget, const GravitySpec &gravity)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size(), gravity);
}

void FlowContainer::AddWidgetImpl(Widget *widget, size_t index, const GravitySpec &gravity)
{
	if (mWidgetsIndexed.size() < index)
		throw out_of_range("Index must be within [0, size].");

	mWidgetInfos.emplace
	(
		piecewise_construct,
		forward_as_tuple(widget),
		forward_as_tuple
		(
			index,
			gravity
		)
	);

	auto fixStart = mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index, widget) + 1;

	for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
		++mWidgetInfos.at(*fixItr).Index;

	AddWidgetInternal(widget);

	InvalidateLayoutConstraints();
}

void FlowContainer::RemoveWidget(Widget *widget)
{
	if (mWidgetInfos.count(widget))
	{
		size_t index = mWidgetInfos.at(widget).Index;
		auto fixStart = mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index);

		for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
			--mWidgetInfos.at(*fixItr).Index;

		mWidgetInfos.erase(widget);
		RemoveWidgetInternal(widget);

		InvalidateLayoutConstraints();
	}
}

void FlowContainer::RemoveWidget(size_t index)
{
	RemoveWidget(mWidgetsIndexed.at(index));
}

Widget *FlowContainer::GetWidgetByIndex(size_t index) const
{
	return mWidgetsIndexed.at(index);
}

size_t FlowContainer::GetIndexOfWidget(Widget *widget) const
{
	return mWidgetInfos.at(widget).Index;
}

void FlowContainer::SetIndexOfWidget(Widget *widget, size_t index)
{
	size_t index0 = mWidgetInfos.at(widget).Index;
	size_t index1 = index;

	mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index0);
	mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index1, widget);

	for (size_t i = min(index0, index1); i <= max(index0, index1); ++i)
		mWidgetInfos.at(mWidgetsIndexed[i]).Index = i;

	InvalidateLayoutPlacements();
}

void FlowContainer::SetWidgetSpecifiedGravity(Widget *widget, const GravitySpec &gravity)
{
	mWidgetInfos.at(widget).Gravity = gravity;
	InvalidateLayoutPlacements();
}

void FlowContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	InvalidateLayoutSizes();
}

void FlowContainer::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	InvalidateLayoutPlacements();
}

void FlowContainer::HandleArrangementBoxChanged(Widget *widget, const Box &oldBox, const Box &newBox)
{
	if (widget->GetIsBeingDragged())
		InvalidateLayoutPlacements();
}

void FlowContainer::HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints)
{
	InvalidateLayoutConstraints();
}

void FlowContainer::HandleArrangementSemiresolvedSizeChanged
(
	Widget *widget, const SizeSemiresolved &oldSemiresolvedSize, const SizeSemiresolved &newSemiresolvedSize
)
{
	InvalidateLayoutConstraints();
}

void FlowContainer::HandleWidgetReleased(Widget *widget)
{
	// TODO: ...
	// TODO: Update Indexes
	// TODO: InvalidateLayoutConstraints or InvalidateLayoutSizes
}

void FlowContainer::InvalidateLayoutConstraints()
{
	UpdateLayoutConstraints();
	UpdateLayoutSizes();
	UpdateLayoutPlacements();
}

void FlowContainer::InvalidateLayoutSizes()
{
	UpdateLayoutSizes();
	UpdateLayoutPlacements();
}

void FlowContainer::InvalidateLayoutPlacements()
{
	UpdateLayoutPlacements();
}

void FlowContainer::UpdateLayoutConstraints()
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	X(mSizeAllocations).Reset();
	Y(mSizeAllocations).Reset();
	Z(mSizeAllocations).Reset();

	// TODO: More sophisticated size constraint system that offers a range of minimum sizes (e.g. [2m, 1m, 1m] vs [1m, 2m, 1m]).

	const Flow flow = GetEffectiveFlow();
	const Axis primaryAxis = flow.GetPrimaryAxis();
	const Axis secondaryAxis = flow.GetSecondaryAxis();
	const Axis tertiaryAxis = flow.GetTertiaryAxis();

	Length maxPrimary = Length::from_value(0);
	Length maxTertiary = Length::from_value(0);

	for (const auto &widget : mWidgetsIndexed)
	{
		const auto &widgetArrangementSize = GetArrangementSize(widget);
		maxPrimary = max(maxPrimary, primaryAxis(widgetArrangementSize));
		maxTertiary = max(maxTertiary, tertiaryAxis(widgetArrangementSize));
	}

	Length totalSecondary = Length::from_value(0);
	Length rowPrimary = Length::from_value(0);
	Length rowSecondary = Length::from_value(0);
	for (const auto &widget : mWidgetsIndexed)
	{
		const auto &widgetArrangementSizeMin = widget->GetMinimumResolvedArrangementSize();

		X(mSizeAllocations).Accumulate(X(widgetArrangementSizeMin));
		Y(mSizeAllocations).Accumulate(Y(widgetArrangementSizeMin));
		Z(mSizeAllocations).Accumulate(Z(widgetArrangementSizeMin));

		// TODO: Use epsilon?
		if (maxPrimary < rowPrimary + primaryAxis(widgetArrangementSizeMin))
		{
			totalSecondary += rowSecondary;
			rowPrimary = Length::from_value(0);
			rowSecondary = Length::from_value(0);
		}

		rowPrimary += primaryAxis(widgetArrangementSizeMin);
		rowSecondary = max(rowSecondary, secondaryAxis(widgetArrangementSizeMin));
	}
	totalSecondary += rowSecondary;

	SizeConstraints sizeConstraints;

	sizeConstraints.Minimum =
		primaryAxis.GetPositiveUnitVec()*maxPrimary + secondaryAxis.GetPositiveUnitVec()*totalSecondary + tertiaryAxis.GetPositiveUnitVec()*maxTertiary;
	sizeConstraints.Preferred =
		primaryAxis.GetPositiveUnitVec()*maxPrimary + secondaryAxis.GetPositiveUnitVec()*totalSecondary + tertiaryAxis.GetPositiveUnitVec()*maxTertiary;
	sizeConstraints.Maximum = { infLength, infLength, infLength };

	SetSizeConstraints(sizeConstraints);
}

void FlowContainer::UpdateLayoutSizes()
{
	const auto containerSize = GetSize();
	vec<double, 3> containerRatios;

	X(containerRatios) = X(mSizeAllocations).GetContainerRatio(X(containerSize));
	Y(containerRatios) = Y(mSizeAllocations).GetContainerRatio(Y(containerSize));
	Z(containerRatios) = Z(mSizeAllocations).GetContainerRatio(Z(containerSize));

	for (auto *widget : mWidgetsIndexed)
	{
		const auto widgetArrangementSizeSemiresolved = widget->GetSemiresolvedArrangementSize();

		SetArrangementSize
		(
			widget,
			widgetArrangementSizeSemiresolved.Resolve(containerSize, containerRatios)
		);
	}
}

void FlowContainer::UpdateLayoutPlacements()
{
	const auto gravity = GetEffectiveGravity();

	const auto size = GetSize();
	const Flow flow = GetEffectiveFlow();
	const Axis primaryAxis = flow.GetPrimaryAxis();
	const Axis secondaryAxis = flow.GetSecondaryAxis();
	const Axis tertiaryAxis = flow.GetTertiaryAxis();
	const LinearDirection primaryLinDir = flow.PrimaryLinearDirection;
	const LinearDirection secondaryLinDir = flow.SecondaryLinearDirection;

	const auto sizePrimary = primaryAxis(size);
	const auto sizeTertiary = tertiaryAxis(size);

	vector<pair<size_t, size_t>> rows;
	vector<Length> rowPrimaries;
	vector<Length> rowSecondaries;
	Length occupiedSecondary = Length::from_value(0);

	size_t rowBegin = 0;
	while (rowBegin < mWidgetsIndexed.size())
	{
		Length rowPrimary = Length::from_value(0);
		Length rowSecondary = Length::from_value(0);

		size_t rowEnd;
		for (rowEnd = rowBegin; rowEnd < mWidgetsIndexed.size(); ++rowEnd)
		{
			const auto widget = mWidgetsIndexed[rowEnd];
			const auto &widgetArrangementSize = GetArrangementSize(widget);

			// TODO: Use epsilon?

			// We have to place widgets somewhere, so make sure that the first widget of a row is always placed.
			if
			(
				rowBegin == rowEnd or
				rowPrimary + primaryAxis(widgetArrangementSize) <= sizePrimary
			)
			{
				rowPrimary += primaryAxis(widgetArrangementSize);
				rowSecondary = max(rowSecondary, secondaryAxis(widgetArrangementSize));
			}
			else
				break;
		}

		rows.emplace_back(rowBegin, rowEnd);
		rowPrimaries.emplace_back(rowPrimary);
		rowSecondaries.emplace_back(rowSecondary);
		rowBegin = rowEnd;
		occupiedSecondary += rowSecondary;
	}

	if (rowSecondaries.size() > 0)
	{
		const auto gravityPrimary = primaryAxis(gravity.GetVector());
		const auto gravitySecondary = secondaryAxis(gravity.GetVector());

		Length s = gravitySecondary * (secondaryAxis(size) - occupiedSecondary)/2;
		s -= int_fast8_t(secondaryLinDir) * occupiedSecondary/2;

		for (size_t r = 0; r < rows.size(); ++r)
		{
			const auto rowSecondary = rowSecondaries[r];
			s += int_fast8_t(secondaryLinDir) * rowSecondary/2;

			if (rows[r].second - rows[r].first > 0)
			{
				Length p = gravityPrimary * (sizePrimary - rowPrimaries[r])/2;
				const auto firstWidgetPrimary = primaryAxis(GetArrangementSize(mWidgetsIndexed[rows[r].first]));
				p -= int_fast8_t(primaryLinDir) * rowPrimaries[r]/2;

				for (size_t i = rows[r].first; i < rows[r].second; ++i)
				{
					const auto &widget = mWidgetsIndexed[i];
					const auto widgetSize = GetArrangementSize(widget);
					const auto widgetSizePrimary = primaryAxis(widgetSize);
					const auto widgetGravity = mWidgetInfos.at(widget).Gravity.Compute(flow);

					p += int_fast8_t(primaryLinDir) * widgetSizePrimary/2;

					vec<Length, 3> position;
					primaryAxis(position) = p;
					secondaryAxis(position) = s;
					tertiaryAxis(position) = Length::from_value(0);

					secondaryAxis(position) +=
						secondaryAxis(widgetGravity.GetVector()) * (rowSecondary - secondaryAxis(widgetSize))/2;
					tertiaryAxis(position) +=
						tertiaryAxis(widgetGravity.GetVector()) * (sizeTertiary - tertiaryAxis(widgetSize))/2;

					SetArrangementPose(widget, Pose(position));

					p += int_fast8_t(primaryLinDir) * widgetSizePrimary/2;
				}
			}

			s += int_fast8_t(secondaryLinDir) * rowSecondary/2;
		}
	}
}
