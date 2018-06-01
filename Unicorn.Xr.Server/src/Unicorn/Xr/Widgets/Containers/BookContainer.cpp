#include "BookContainer.hpp"

#include <stdexcept>

#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Containers/Panel.hpp"
#include "Unicorn/Xr/Widgets/Fencing/SquareFence.hpp"

using namespace std;
using namespace boost::qvm;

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
	mTopPageFirstIndex(0),
	mTopPagesCount(2),
	mDirection(direction)
{
}

void BookContainer::AddWidgetImpl(const shared_ptr<Widget> &widget)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size());
}

void BookContainer::AddWidgetImpl(const shared_ptr<Widget> &widget, size_t index)
{
	AddWidgetImpl(widget, index, SizeMode::MaximizedPreferred);
}

void BookContainer::AddWidgetImpl(const shared_ptr<Widget> &widget, size_t index, SizeMode sizeMode)
{
	// TODO: Throw error if Widget not auto-sized and Size Modes not Manual.

	if (mWidgetsIndexed.size() < index)
		throw out_of_range("Index must be within [0, size].");

	mWidgetInfos.emplace
	(
		piecewise_construct,
		forward_as_tuple(widget),
		forward_as_tuple
		(
			index,
			sizeMode
		)
	);

	auto fixStart = mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index, widget) + 1;

	for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
		++mWidgetInfos.at(*fixItr).Index;

	AddWidgetInternal(widget);

	UpdateWidgetRules(widget);
	UpdateWidgetSize(widget);
	UpdateSizeSpecs();
	UpdatePlacement();
}

void BookContainer::RemoveWidget(const shared_ptr<Widget> &widget)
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

size_t BookContainer::GetFirstTopPageIndex() const
{
	return mTopPageFirstIndex;
}

void BookContainer::SetFirstTopPageIndex(size_t index)
{
	mTopPageFirstIndex = index;
	UpdatePlacement();
}

size_t BookContainer::GetTopPagesCount() const
{
	return mTopPagesCount;
}

void BookContainer::SetTopPagesCount(size_t count)
{
	mTopPagesCount = count;
	UpdatePlacement();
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

void BookContainer::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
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

shared_ptr<Compartment> BookContainer::CreateCompartment(const shared_ptr<Widget> &widget) const
{
	return yield_shared(new Compartment(widget, yield_shared(new SquareFence())));
}

void BookContainer::HandleWidgetSizeSpecsChanged(const shared_ptr<Widget> &widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs)
{
	UpdateWidgetSize(widget);
	UpdateSizeSpecs();
}

void BookContainer::HandleWidgetIsAutoSizedChanged(const shared_ptr<Widget> &widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	if (oldIsAutoSized && !newIsAutoSized)
	{
		// TODO: SetSizeMode
	}
}

void BookContainer::HandleWidgetMovedOrResized(const shared_ptr<Widget> &widget, const Box &oldBox, const Box &newBox)
{
	if (oldBox.Pose != newBox.Pose)
		UpdatePlacement();

	if (oldBox.Size != newBox.Size)
		UpdateSizeSpecs();
}

namespace
{
	inline vec<double, 3> cwise_product(const vec<double, 3> &a, const vec<double, 3> &b)
	{
		return { X(a) * X(b), Y(a) * Y(b), Z(a) * Z(b) };
	}

	inline double cwise_product_sum(const vec<double, 3> &a, const vec<double, 3> &b)
	{
		return X(a) * X(b) + Y(a) * Y(b) + Z(a) * Z(b);
	}

	inline vec<bool, 3> cwise_not(const vec<bool, 3> &v)
	{
		return { !X(v), !Y(v), !Z(v) };
	}

	inline vec<bool, 3> cwise_or(const vec<bool, 3> &a, const vec<bool, 3> &b)
	{
		return { X(a) || X(b), Y(a) || Y(b), Z(a) || Z(b) };
	}

	inline double OneWayClamp(double val, double clamp, double dir)
	{
		if (dir == 0)
			return clamp;
		else if (dir < 0)
			return max(val, clamp);
		else
			return min(val, clamp);
	}
}

void BookContainer::HandleWidgetReleased(const shared_ptr<Widget> &widget)
{
	// TODO: Finish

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

void BookContainer::UpdatePlacement()
{
	const ContentFlow &flow = GetFlow();
	const ContentDirection alongDir = GetDirection().GetPhysicalDirection(flow);
	const ContentDirection depthDir = flow.GetTertiaryPhysicalDirection();

	const double containerDepth = depthDir.GetAxisAlignedComponentOf(GetSize());
	double pageAlongSize = 0;
	double pageDepth = 0;

	for (const auto &widgetInfoPair : mWidgetInfos)
	{
		const auto &widget = widgetInfoPair.first;
		const auto &widgetSize = widget->GetSize();

		pageAlongSize = max(pageAlongSize, alongDir.GetAxisAlignedComponentOf(widgetSize));
		pageDepth = max(pageDepth, depthDir.GetAxisAlignedComponentOf(widgetSize));
	}

	const double stackPageDepth = min(pageDepth, (containerDepth - pageDepth)/mWidgetsIndexed.size());
	const size_t topPagesCount = GetTopPagesCount();
	const size_t topPagesBeginIndex = GetFirstTopPageIndex();
	const size_t topPagesEndIndex = topPagesBeginIndex + topPagesCount;

	for (size_t i = 0; i < topPagesBeginIndex; ++i)
	{
		const auto &widget = mWidgetsIndexed.at(i);
		const auto iP = topPagesBeginIndex - i - 1;

		const double depth = -containerDepth/2.0 + 1.5*pageDepth + (iP * stackPageDepth);
		const double along = -((max<size_t>(2, topPagesCount) - 1)/2.0) * pageAlongSize;

		SetArrangementPose(widget, Pose(along * alongDir.GetUnitVec() + depth * depthDir.GetUnitVec()));
	}

	for (size_t i = max<size_t>(0, topPagesBeginIndex); i < min<size_t>(topPagesEndIndex, mWidgetsIndexed.size()); ++i)
	{
		const auto &widget = mWidgetsIndexed.at(i);
		const auto iT = i - topPagesBeginIndex;

		const double depth = -containerDepth/2.0 + pageDepth/2;
		const double along = pageAlongSize * (iT - (topPagesCount - 1)/2.0);

		SetArrangementPose(widget, Pose(along * alongDir.GetUnitVec() + depth * depthDir.GetUnitVec()));
	}

	for (size_t i = topPagesEndIndex; i < mWidgetsIndexed.size(); ++i)
	{
		const auto &widget = mWidgetsIndexed.at(i);
		const auto iN = i - topPagesEndIndex;

		const double depth = -containerDepth/2.0 + 1.5*pageDepth + (iN * stackPageDepth);
		const double along = ((max<size_t>(2, topPagesCount) - 1)/2.0) * pageAlongSize;

		SetArrangementPose(widget, Pose(along * alongDir.GetUnitVec() + depth * depthDir.GetUnitVec()));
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
	constexpr double inf = numeric_limits<double>::infinity();

	const auto &flow = GetFlow();
	const ContentDirection alongDir = GetDirection().GetPhysicalDirection(flow);
	const ContentDirection acrossDir = flow.GetPhysicalDirection(Compliment(GetDirection().Axis));
	const ContentDirection depthDir = flow.GetTertiaryPhysicalDirection();

	double pageAlongSize = 0;
	double pageAcrossSize = 0;
	double pageDepth = 0;

	for (const auto &widgetInfoPair : mWidgetInfos)
	{
		const auto &widget = widgetInfoPair.first;
		const auto &widgetSize = widget->GetSize();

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

	sizeSpecs.Maximum = {inf, inf, inf};

	SetSizeSpecs(sizeSpecs);
}

void BookContainer::UpdateWidgetRules(const shared_ptr<Widget> &widget)
{
	SetWidgetProgrammerMovable(widget, false);
	SetWidgetUserMovable(widget, false);

	vec<bool, 3> resizableDimensions { false, false, false };

	SetWidgetProgrammerResizableDimensions(widget, resizableDimensions);
	SetWidgetUserResizableDimensions(widget, resizableDimensions);
}

void BookContainer::UpdateWidgetSize(const shared_ptr<Widget> &widget)
{
	const auto &widgetInfo = mWidgetInfos.at(widget);

	const ContentFlow &flow = GetFlow();
	const ContentDirection alongDir = GetDirection().GetPhysicalDirection(flow);
	const ContentDirection acrossDir = flow.GetPhysicalDirection(Compliment(GetDirection().Axis));
	const ContentDirection depthDir = flow.GetTertiaryPhysicalDirection();

	double maxPageAlongSize = 0;
	double maxPageAcrossSize = 0;
	double maxPageDepth = 0;

	for (const auto &widgetInfoPair : mWidgetInfos)
	{
		const auto &otherWidget = widgetInfoPair.first;
		const auto &otherWidgetPrfSize = GetPreferredArrangementSize(otherWidget);

		maxPageAlongSize = max(maxPageAlongSize, alongDir.GetAxisAlignedComponentOf(otherWidgetPrfSize));
		maxPageAcrossSize = max(maxPageAcrossSize, acrossDir.GetAxisAlignedComponentOf(otherWidgetPrfSize));
		maxPageDepth = max(maxPageDepth, depthDir.GetAxisAlignedComponentOf(otherWidgetPrfSize));
	}

	const vec<double, 3> maxPageSize =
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
