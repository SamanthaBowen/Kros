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

#include "BookContainer.hpp"

#include <stdexcept>

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;

BookContainer::BookContainer(DirectionSpec direction) :
	BookContainer("Unnamed Book Container", direction)
{
}

BookContainer::BookContainer
(
	utf8 name,
	DirectionSpec direction
) :
	Container(move(name)),
	mTopPagesRange(0, 2),
	mDirectionSpecified(direction)
{
}

namespace
{
	template <typename T>
	inline T *get_raw(T *ptr)
	{
		return ptr;
	}

	template <typename T>
	inline T *get_raw(const shared_ptr<T> &ptr)
	{
		return ptr.get();
	}
}

template <typename WPtr>
void BookContainer::AddWidgetImpl(WPtr widget)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size());
}

template <typename WPtr>
void BookContainer::AddWidgetImpl(WPtr widget, size_t index)
{
	if (mWidgetsIndexed.size() < index)
		throw out_of_range("Index must be within [0, size].");

	mWidgetIndexes.emplace(get_raw(widget), index);

	auto fixStart = mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index, get_raw(widget)) + 1;

	for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
		++mWidgetIndexes.at(*fixItr);

	AddWidgetInternal(widget);

	UpdateWidgetRules(get_raw(widget));
	UpdateSizeConstraints();
	UpdatePlacement();
}

void BookContainer::RemoveWidget(Widget *widget)
{
	if (mWidgetIndexes.count(widget))
	{
		size_t index = mWidgetIndexes.at(widget);
		auto fixStart = mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index);

		for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
			--mWidgetIndexes.at(*fixItr);

		mWidgetIndexes.erase(widget);
		RemoveWidgetInternal(widget);

		UpdateSizeConstraints();
		UpdatePlacement();
	}
}

pair<ssize_t, ssize_t> BookContainer::GetTopPagesRange() const
{
	return mTopPagesRange;
}

void BookContainer::SetTopPagesRange(const pair<ssize_t, ssize_t> &range)
{
	SetTopPagesRange(range.first, range.second);
}

void BookContainer::SetTopPagesRange(ssize_t begin, ssize_t end)
{
	if (end < begin)
		throw invalid_argument("Invalid Range");

	const ssize_t totalCount = mWidgetsIndexed.size();
	const ssize_t count = end - begin;
	begin = clamp<ssize_t>(begin, -(count - 1), max<ssize_t>(0, totalCount - 1));
	end = clamp<ssize_t>(end, begin + 1, totalCount + (count - 1));

	auto oldValue = exchange(mTopPagesRange, pair<ssize_t, ssize_t> { begin, end });

	if ((oldValue.second - oldValue.first) != count)
		UpdateSizeConstraints();

	UpdatePlacement();

	mTopPagesRangeChanged(oldValue, pair<ssize_t, ssize_t> { begin, end });
}

ssize_t BookContainer::GetFirstTopPageIndex() const
{
	return mTopPagesRange.first;
}

void BookContainer::SetFirstTopPageIndex(ssize_t index)
{
	SetTopPagesRange(index, index + (mTopPagesRange.second - mTopPagesRange.first));
}

size_t BookContainer::GetTopPagesCount() const
{
	return mTopPagesRange.second - mTopPagesRange.first;
}

void BookContainer::SetTopPagesCount(size_t count)
{
	SetTopPagesRange(mTopPagesRange.first, mTopPagesRange.first + count);
}

DirectionSpec BookContainer::GetSpecifiedDirection() const
{
	return mDirectionSpecified;
}

void BookContainer::SetSpecifiedDirection(DirectionSpec direction)
{
	mDirectionSpecified = direction;
	UpdateEffectiveDirection();
}

Direction BookContainer::GetEffectiveDirection() const
{
	return mDirectionSpecified.Compute(GetEffectiveFlow());
}

void BookContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	if (oldSize != newSize)
	{
		UpdateWidgetArrangementSizes();
		UpdatePlacement();
	}
}

void BookContainer::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateEffectiveDirection();
}

void BookContainer::HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints)
{
	UpdateSizeConstraints();
}

void BookContainer::HandleWidgetReleased(Widget *widget)
{
	const auto index = mWidgetIndexes.at(widget);

	size_t offset = GetIndexFromPosition(widget->GetPosition()) - index;

	SetFirstTopPageIndex(GetFirstTopPageIndex() - offset);
	UpdatePlacement();
}

size_t BookContainer::GetIndexFromPosition(const vec<Length, 3> &position) const
{
	const auto alongDir = GetEffectiveDirection();
	const auto depthDir = Direction::Back;

	const auto containerDepth = depthDir.Axis(GetSize());
	Length pageAlongSize = 0 * si::meters;
	Length pageDepth = 0 * si::meters;

	for (const auto &widget : mWidgetsIndexed)
	{
		const auto &widgetSize = GetArrangementSize(widget);

		pageAlongSize = max(pageAlongSize, alongDir.Axis(widgetSize));
		pageDepth = max(pageDepth, depthDir.Axis(widgetSize));
	}

	const auto stackPageDepth = min(pageDepth, (containerDepth - pageDepth)/mWidgetsIndexed.size());
	const size_t topPagesCount = GetTopPagesCount();
	const auto topPagesBeginIndex = GetFirstTopPageIndex();
	const auto topPagesEndIndex = topPagesBeginIndex + topPagesCount;

	const auto along = alongDir.dot(position);
	const auto depth = depthDir.dot(position);

	if (depth < (-containerDepth/2.0 + pageDepth))
	{
		size_t iT;

		iT = along/pageAlongSize + (topPagesCount)/2.0;
		iT = clamp<size_t>(iT, 0, topPagesCount);
		return iT + topPagesBeginIndex;
	}
	else
	{
		if (along < Length::from_value(0))
		{
			size_t iP;

			iP = (depth + containerDepth/2.0 - pageDepth)/stackPageDepth;
			return -(iP - topPagesBeginIndex + 1);
		}
		else
		{
			size_t iN;

			iN = (depth + containerDepth/2.0 - pageDepth)/stackPageDepth;
			return iN + topPagesEndIndex;
		}
	}
}

void BookContainer::UpdatePlacement()
{
	const auto alongDir = GetEffectiveDirection();
	const auto depthDir = Direction::Back;

	const auto containerDepth = depthDir.Axis(GetSize());
	Length pageAlongSize = 0;
	Length pageDepth = 0;

	for (const auto &widget : mWidgetsIndexed)
	{
		const auto &widgetSize = GetArrangementSize(widget);

		pageAlongSize = max(pageAlongSize, alongDir.Axis(widgetSize));
		pageDepth = max(pageDepth, depthDir.Axis(widgetSize));
	}

	const auto stackPageDepth = min(pageDepth, (containerDepth - pageDepth)/mWidgetsIndexed.size());
	const size_t topPagesCount = GetTopPagesCount();
	const auto topPagesBeginIndex = GetFirstTopPageIndex();
	const auto topPagesEndIndex = topPagesBeginIndex + topPagesCount;

	for (ssize_t i = 0; i < mWidgetsIndexed.size(); ++i)
	{
		const auto &widget = mWidgetsIndexed.at(i);

		if (!widget->GetIsBeingDragged())
		{
			Length depth;
			Length along;

			if (i < topPagesBeginIndex)
			{
				const auto iP = topPagesBeginIndex - i - 1;

				depth = -containerDepth/2.0 + 1.5*pageDepth + (iP * stackPageDepth);
				along = -((max<size_t>(2, topPagesCount) - 1)/2.0) * pageAlongSize;
			}
			else if (i < topPagesEndIndex)
			{
				const auto iT = i - topPagesBeginIndex;

				depth = -containerDepth/2.0 + pageDepth/2;
				along = pageAlongSize * (iT - (topPagesCount - 1)/2.0);
			}
			else
			{
				const auto iN = i - topPagesEndIndex;

				depth = -containerDepth/2.0 + 1.5*pageDepth + (iN * stackPageDepth);
				along = ((max<size_t>(2, topPagesCount) - 1)/2.0) * pageAlongSize;
			}

			const auto position = along * alongDir.GetUnitVec() + depth * depthDir.GetUnitVec();
			SetArrangementPose(widget, Pose(position));
		}
	}
}

void BookContainer::UpdateWidgetRules(Widget *widget)
{
	SetWidgetProgrammerMovable(widget, false);
	SetWidgetUserMovable(widget, true);
}

namespace
{
	constexpr auto zeroLength = Length::from_value(0);
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());
}

void BookContainer::UpdateSizeConstraints()
{
	const auto alongAxis = GetEffectiveDirection().Axis;
	const auto acrossAxis = alongAxis.GetComplimentaryAxis();
	const auto depthAxis = Axis::Z;
	const size_t alongPagesCount = max<size_t>(2, GetTopPagesCount());

	vec<Length, 3> minimumSize = { zeroLength, zeroLength, zeroLength };
	Length totalDepth = zeroLength;

	mSizeAllocationAlong.Reset();
	mSizeAllocationAcross.Reset();
	mSizeAllocationDepth.Reset();

	for (const auto *widget : mWidgetsIndexed)
	{
		const auto widgetArrangementSizeSemiresolved = widget->GetSemiresolvedArrangementSize();
		const auto widgetArrangementSizeMinimum = widget->GetMinimumResolvedArrangementSize();

		X(minimumSize) = max(X(minimumSize), X(widgetArrangementSizeMinimum));
		Y(minimumSize) = max(Y(minimumSize), Y(widgetArrangementSizeMinimum));
		Z(minimumSize) = max(Z(minimumSize), Z(widgetArrangementSizeMinimum));

		totalDepth += Z(widgetArrangementSizeMinimum);

		mSizeAllocationAlong.Accumulate(alongPagesCount * alongAxis(widgetArrangementSizeSemiresolved));
		mSizeAllocationAcross.Accumulate(acrossAxis(widgetArrangementSizeSemiresolved));
		mSizeAllocationDepth.Accumulate(depthAxis(widgetArrangementSizeSemiresolved));
	}

	alongAxis(minimumSize) *= alongPagesCount;
	Z(minimumSize) *= 2;
	Z(minimumSize) = min(Z(minimumSize), totalDepth);

	SetSizeConstraints
	(
		minimumSize,
		{ X(minimumSize), Y(minimumSize), totalDepth },
		{ infLength, infLength, infLength }
	);
}

void BookContainer::UpdateWidgetArrangementSizes()
{
	const auto containerSize = GetSize();
	vec<double, 3> containerRatios;

	switch (GetEffectiveDirection().Axis)
	{
		case Axis::X:
			X(containerRatios) = mSizeAllocationAlong.GetContainerRatio(X(containerSize));
			Y(containerRatios) = mSizeAllocationAcross.GetContainerRatio(Y(containerSize));
			break;
		case Axis::Y:
			X(containerRatios) = mSizeAllocationAcross.GetContainerRatio(X(containerSize));
			Y(containerRatios) = mSizeAllocationAlong.GetContainerRatio(Y(containerSize));
			break;
		case Axis::Z:
			throw logic_error("Z-direction Book Containers not supported.");
	}

	Z(containerRatios) = mSizeAllocationDepth.GetContainerRatio(Z(containerSize));

	for (auto *const widget : mWidgetsIndexed)
	{
		const auto widgetArrangementSizeSemiresolved = widget->GetSemiresolvedArrangementSize();

		SetArrangementSize(widget, widgetArrangementSizeSemiresolved.Resolve(containerSize, containerRatios));
	}
}

void BookContainer::UpdateEffectiveDirection()
{
	UpdateSizeConstraints();
	UpdateWidgetArrangementSizes();
	UpdatePlacement();
}

namespace Kros::XrUi::Widgets::Containers
{
	template void BookContainer::AddWidgetImpl<Widget*>(Widget*);
	template void BookContainer::AddWidgetImpl<Widget*>(Widget*, size_t);
	template void BookContainer::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &);
	template void BookContainer::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, size_t);
}
