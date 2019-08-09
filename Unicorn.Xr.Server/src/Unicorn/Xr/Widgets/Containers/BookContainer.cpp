#include "BookContainer.hpp"

#include <stdexcept>

#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Containers/Panel.hpp"
#include "Unicorn/Xr/Widgets/Fencing/SquareFence.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Fencing;

BookContainer::WidgetInfo::WidgetInfo
(
	size_t index,
	enum SizeMode sizeMode
) :
	Index(index),
	SizeMode(sizeMode)
{
}

BookContainer::BookContainer(ContentDirection direction) :
	BookContainer("Unnamed Book Container", direction)
{
}

BookContainer::BookContainer
(
	const utf8 &name,
	ContentDirection direction
) :
	Container(name),
	mTopPagesRange(0, 2),
	mDirection(direction)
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
	SizeMode sizeMode;

	if (widget->GetIsAutoSized())
		sizeMode = SizeMode::MaximizedPreferred;
	else
		sizeMode = SizeMode::Manual;

	AddWidgetImpl(widget, index, sizeMode);
}

template <typename WPtr>
void BookContainer::AddWidgetImpl(WPtr widget, size_t index, SizeMode sizeMode)
{
	if (sizeMode != SizeMode::Manual && widget->GetIsAutoSized())
			throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	if (mWidgetsIndexed.size() < index)
		throw out_of_range("Index must be within [0, size].");

	mWidgetInfos.emplace
	(
		piecewise_construct,
		forward_as_tuple(get_raw(widget)),
		forward_as_tuple
		(
			index,
			sizeMode
		)
	);

	auto fixStart = mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index, get_raw(widget)) + 1;

	for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
		++mWidgetInfos.at(*fixItr).Index;

	AddWidgetInternal(widget);

	UpdateWidgetRules(get_raw(widget));
	UpdateWidgetSize(get_raw(widget));
	UpdateSizeSpecs();
	UpdatePlacement();
}

void BookContainer::RemoveWidget(Widget *widget)
{
	if (mWidgetInfos.count(widget))
	{
		size_t index = mWidgetInfos.at(widget).Index;
		auto fixStart = mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index);

		for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
			--mWidgetInfos.at(*fixItr).Index;

		mWidgetInfos.erase(widget);
		RemoveWidgetInternal(widget);

		UpdateSizeSpecs();
		UpdatePlacement();
	}
}

BookContainer::SizeMode BookContainer::GetWidgetSizeMode(Widget *widget) const
{
	return mWidgetInfos.at(widget).SizeMode;
}

void BookContainer::SetWidgetSizeMode(Widget *widget, SizeMode sizeMode)
{
	if (sizeMode != SizeMode::Manual && widget->GetIsAutoSized())
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	mWidgetInfos.at(widget).SizeMode = sizeMode;
	UpdateWidgetSize(widget);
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
		UpdateSizeSpecs();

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

ContentDirection BookContainer::GetDirection() const
{
	return mDirection;
}

void BookContainer::SetDirection(ContentDirection direction)
{
	mDirection = direction;
	UpdatePhysicalDirection();
}

void BookContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	if (oldSize != newSize)
	{
		for (auto &&widgetInfoPair : mWidgetInfos)
			UpdateWidgetSize(widgetInfoPair.first);

		UpdatePlacement();
	}
}

void BookContainer::HandleFlowChanged(const ContentFlow &oldFlow, const ContentFlow &newFlow)
{
	UpdatePhysicalDirection();
}

unique_ptr<Compartment> BookContainer::CreateCompartment(Widget *widget)
{
	return unique_ptr<Compartment>(new Compartment(widget, make_unique<SquareFence>(), this));
}

void BookContainer::HandleWidgetSizeSpecsChanged(Widget *widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs)
{
	UpdateWidgetSize(widget);
	UpdateSizeSpecs();
}

void BookContainer::HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	if (oldIsAutoSized && !newIsAutoSized)
		SetWidgetSizeMode(widget, SizeMode::Manual);
}

void BookContainer::HandleWidgetMovedOrResized(Widget *widget, const Box &oldBox, const Box &newBox)
{
	if (oldBox.Pose != newBox.Pose)
		UpdatePlacement();

	if (oldBox.Size != newBox.Size)
		UpdateSizeSpecs();
}

void BookContainer::HandleWidgetReleased(Widget *widget)
{
	const auto &widgetInfo = mWidgetInfos.at(widget);

	size_t offset = GetIndexFromPosition(widget->GetPosition()) - widgetInfo.Index;

	SetFirstTopPageIndex(GetFirstTopPageIndex() - offset);
	UpdatePlacement();
}

namespace
{
	constexpr ContentAxis Compliment(ContentAxis axis)
	{
		switch (axis)
		{
			case ContentAxis::LogicalPrimary:
				return ContentAxis::LogicalSecondary;
			case ContentAxis::LogicalSecondary:
				return ContentAxis::LogicalPrimary;
			case ContentAxis::X:
				return ContentAxis::Y;
			case ContentAxis::Y:
				return ContentAxis::X;
			case ContentAxis::LogicalTertiary:
			case ContentAxis::Z:
				throw invalid_argument("The Logical Tertiary axis and Z axis has no compliment.");
		}
	}
}

size_t BookContainer::GetIndexFromPosition(const vec<Length, 3> &position) const
{
	const ContentFlow &flow = GetFlow();
	const ContentDirection alongDir = GetDirection().GetPhysicalDirection(flow);
	const ContentDirection depthDir = flow.GetTertiaryPhysicalDirection();

	const auto containerDepth = depthDir.GetAxisAlignedComponentOf(GetSize());
	Length pageAlongSize = 0 * si::meters;
	Length pageDepth = 0 * si::meters;

	for (const auto &widgetInfoPair : mWidgetInfos)
	{
		const auto &widget = widgetInfoPair.first;
		const auto &widgetSize = GetArrangementSize(widget);

		pageAlongSize = max(pageAlongSize, alongDir.GetAxisAlignedComponentOf(widgetSize));
		pageDepth = max(pageDepth, depthDir.GetAxisAlignedComponentOf(widgetSize));
	}

	const auto stackPageDepth = min(pageDepth, (containerDepth - pageDepth)/mWidgetsIndexed.size());
	const size_t topPagesCount = GetTopPagesCount();
	const auto topPagesBeginIndex = GetFirstTopPageIndex();
	const auto topPagesEndIndex = topPagesBeginIndex + topPagesCount;

	const auto along = alongDir.GetDirectedComponentOf(position);
	const auto depth = depthDir.GetDirectedComponentOf(position);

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
	const ContentFlow &flow = GetFlow();
	const ContentDirection alongDir = GetDirection().GetPhysicalDirection(flow);
	const ContentDirection depthDir = flow.GetTertiaryPhysicalDirection();

	const auto containerDepth = depthDir.GetAxisAlignedComponentOf(GetSize());
	Length pageAlongSize = 0;
	Length pageDepth = 0;

	for (const auto &widgetInfoPair : mWidgetInfos)
	{
		const auto &widget = widgetInfoPair.first;
		const auto &widgetSize = GetArrangementSize(widget);

		pageAlongSize = max(pageAlongSize, alongDir.GetAxisAlignedComponentOf(widgetSize));
		pageDepth = max(pageDepth, depthDir.GetAxisAlignedComponentOf(widgetSize));
	}

	const auto stackPageDepth = min(pageDepth, (containerDepth - pageDepth)/mWidgetsIndexed.size());
	const size_t topPagesCount = GetTopPagesCount();
	const auto topPagesBeginIndex = GetFirstTopPageIndex();
	const auto topPagesEndIndex = topPagesBeginIndex + topPagesCount;

	for (ssize_t i = 0; i < mWidgetsIndexed.size(); ++i)
	{
		const auto &widget = mWidgetsIndexed.at(i);

		if (!GetCompartment(widget)->GetGrabbed())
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

void BookContainer::UpdatePhysicalDirection()
{
	for (auto &&widgetInfoPair : mWidgetInfos)
		UpdateWidgetSize(widgetInfoPair.first);

	UpdateSizeSpecs();
	UpdatePlacement();
}

void BookContainer::UpdateSizeSpecs()
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	const auto &flow = GetFlow();
	const ContentDirection alongDir = GetDirection().GetPhysicalDirection(flow);
	const ContentDirection acrossDir = flow.GetPhysicalDirection(Compliment(GetDirection().Axis));
	const ContentDirection depthDir = flow.GetTertiaryPhysicalDirection();

	auto pageAlongSize = Length::from_value(0);
	auto pageAcrossSize = Length::from_value(0);
	auto pageDepth = Length::from_value(0);

	for (const auto &widgetInfoPair : mWidgetInfos)
	{
		const auto &widget = widgetInfoPair.first;
		const auto &widgetSize = GetArrangementSize(widget);

		pageAlongSize = max(pageAlongSize, alongDir.GetAxisAlignedComponentOf(widgetSize));
		pageAcrossSize = max(pageAcrossSize, acrossDir.GetAxisAlignedComponentOf(widgetSize));
		pageDepth = max(pageDepth, depthDir.GetAxisAlignedComponentOf(widgetSize));
	}

	SizeSpecs sizeSpecs;

	sizeSpecs.Minimum =
		alongDir.GetPositiveUnitVec() * max<size_t>(2, GetTopPagesCount()) * pageAlongSize +
		acrossDir.GetPositiveUnitVec() * pageAcrossSize +
		depthDir.GetPositiveUnitVec() * 2 * pageDepth;

	sizeSpecs.Preferred =
		alongDir.GetPositiveUnitVec() * max<size_t>(2, GetTopPagesCount()) * pageAlongSize +
		acrossDir.GetPositiveUnitVec() * pageAcrossSize +
		depthDir.GetPositiveUnitVec() * mWidgetsIndexed.size() * pageDepth;

	sizeSpecs.Maximum = { infLength, infLength, infLength };

	SetSizeSpecs(sizeSpecs);
}

void BookContainer::UpdateWidgetRules(Widget *widget)
{
	SetWidgetProgrammerMovable(widget, false);
	SetWidgetUserMovable(widget, true);

	vec<bool, 3> resizableDimensions { false, false, false };

	SetWidgetProgrammerResizableDimensions(widget, resizableDimensions);
	SetWidgetUserResizableDimensions(widget, resizableDimensions);
}

void BookContainer::UpdateWidgetSize(Widget *widget)
{
	const auto &widgetInfo = mWidgetInfos.at(widget);

	const ContentFlow &flow = GetFlow();
	const ContentDirection alongDir = GetDirection().GetPhysicalDirection(flow);
	const ContentDirection acrossDir = flow.GetPhysicalDirection(Compliment(GetDirection().Axis));
	const ContentDirection depthDir = flow.GetTertiaryPhysicalDirection();

	auto maxPageAlongSize = Length::from_value(0);
	auto maxPageAcrossSize = Length::from_value(0);
	auto maxPageDepth = Length::from_value(0);

	for (const auto &widgetInfoPair : mWidgetInfos)
	{
		const auto &otherWidget = widgetInfoPair.first;
		const auto &otherWidgetPrfSize = GetPreferredArrangementSize(otherWidget);

		maxPageAlongSize = max(maxPageAlongSize, alongDir.GetAxisAlignedComponentOf(otherWidgetPrfSize));
		maxPageAcrossSize = max(maxPageAcrossSize, acrossDir.GetAxisAlignedComponentOf(otherWidgetPrfSize));
		maxPageDepth = max(maxPageDepth, depthDir.GetAxisAlignedComponentOf(otherWidgetPrfSize));
	}

	const auto maxPageSize =
		maxPageAlongSize * alongDir.GetPositiveUnitVec() +
		maxPageAcrossSize * acrossDir.GetPositiveUnitVec() +
		maxPageDepth * depthDir.GetPositiveUnitVec();

	switch (widgetInfo.SizeMode)
	{
		case SizeMode::Preferred:
			SetArrangementSize(widget, GetPreferredArrangementSize(widget));
			break;
		case SizeMode::MaximizedPreferred:
			SetArrangementSize(widget, maxPageSize);
			break;
		case SizeMode::Manual:
			break;
	}
}

namespace Unicorn::Xr::Widgets::Containers
{
	template void BookContainer::AddWidgetImpl<Widget*>(Widget*);
	template void BookContainer::AddWidgetImpl<Widget*>(Widget*, size_t);
	template void BookContainer::AddWidgetImpl<Widget*>(Widget*, size_t, SizeMode);
	template void BookContainer::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &);
	template void BookContainer::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, size_t);
	template void BookContainer::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, size_t, SizeMode);
}
