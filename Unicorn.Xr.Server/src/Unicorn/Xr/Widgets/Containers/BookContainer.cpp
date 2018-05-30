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
	mDirection(direction)
{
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
	UpdateSizeSpecs();

	UpdateWidgetSize(widget);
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

void BookContainer::UpdatePlacement()
{
	/* TODO:
	const ContentFlow &flow = GetFlow();
	const ContentDirection physicalDirection = GetDirection().GetPhysicalDirection(flow);
	const ContentDirection depthVec = flow.GetTertiaryPositivePhysicalVector();

	double pageAlongSize = 0;
	double pageDepth = 0;

	for (const auto &widgetInfoPair : mWidgetInfos)
	{
		const auto &widget = widgetInfoPair.first;
		const auto &widgetSize = widget->GetSize();

		pageAlongSize = max(pageAlongSize, physicalDirection.GetAxisAlignedComponentOf(widgetSize));
		pageDepth = max(pageDepth, cwise_product(depthVec, widgetSize));
	}

	const size_t topPagesBeginIndex = GetFirstTopPageIndex();
	const size_t topPagesEndIndex = topPagesBeginIndex + GetTopPagesCount();

	for (size_t i = 0; i < GetFirstPageIndex(); ++i)
	{
		// TODO: Place previous pages.
	}

	for (size_t i = max(0, topPagesBeginIndex); i < min(topPagesEndIndex, mWidgetsIndexed.size()); ++i)
	{
		// TODO: Place top pages.
	}

	for (size_t i = topPagesEndIndex; i < mWidgetsIndexed.size(); ++i)
	{
		// TODO: Place next pages.
	}
	*/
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
	/* TODO:
	constexpr double inf = numeric_limits<double>::infinity();

	const auto &flow = GetFlow();
	const ContentDirection alongDir = GetDirection().GetPhysicalDirection(flow);
	const ContentDirection acrossDir = ;
	const auto depthVec = flow.GetTertiaryPositivePhysicalVector();

	const ContentFlow &flow = GetFlow();
	const ContentDirection physicalDirection = GetDirection().GetPhysicalDirection(flow);

	double pageAlongSize = 0;
	double pageAcrossSize = 0;
	double pageDepth = 0;

	for (const auto &widgetInfoPair : mWidgetInfos)
	{
		const auto &widget = widgetInfoPair.first;
		const auto &widgetSize = widget->GetSize();

		pageAlongSize = max(pageAlongSize, alongDir.GetAxisAlignedComponentOf(widgetSize));
		pageAcrossSize = max(pageAcrossSize, acrossDir.GetAxisAlignedComponentOf(widgetSize));
		pageDepth = max(pageDepth, cwise_product(depthVec, widgetSize));
	}

	SizeSpecs sizeSpecs;

	sizeSpecs.Minimum =
		alongDir.GetPositivePhysicalVector(flow) * GetTopPagesCount() * pageAlongSize +
		acrossDir.GetPostiviePhysicalVector(flow) * pageAcrossSize +
		depthVec * 2 * pageDepth;

	sizeSpecs.Preferred =
		alongDir.GetPositivePhysicalVector(flow) * GetTopPagesCount() * pageAlongSize +
		acrossDir.GetPostiviePhysicalVector(flow) * pageAcrossSize +
		depthVec * mWidgetsIndexed.count() * pageDepth;

	sizeSpecs.Maximum = {inf, inf, inf};

	SetSizeSpecs(sizeSpecs);
	*/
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
	auto &widgetInfo = mWidgetInfos.at(widget);

	vec<double, 3> widgetSize { 0, 0, 0 };

	const auto &flow = GetFlow();

	// TODO: Finish.

	SetArrangementSize(widget, widgetSize);
}
