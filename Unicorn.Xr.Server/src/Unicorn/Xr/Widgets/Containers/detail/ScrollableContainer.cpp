#include "ScrollableContainer.hpp"

#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Containers/Panel.hpp"
#include "Unicorn/Xr/Widgets/Containers/Space.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

template <typename BaseContainer>
inline ScrollableContainer<BaseContainer>::WidgetInfo::WidgetInfo(enum SizeMode sizeMode) :
	SizeMode(sizeMode)
{
}

template <typename BaseContainer>
inline ScrollableContainer<BaseContainer>::WidgetInfo::WidgetInfo() :
	WidgetInfo(SizeMode::Preferred)
{
}

template <typename BaseContainer>
ScrollableContainer<BaseContainer>::ScrollableContainer(const utf8 &name) :
BaseContainer(name)
{
}

template <typename BaseContainer>
bool ScrollableContainer<BaseContainer>::GetGrabTargetable() const
{
	return true;
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::SetWidgetImpl(const shared_ptr<Widget> &widget)
{
	if (widget->GetIsAutoSized())
		SetWidgetImpl(widget, SizeMode::Preferred);
	else
		SetWidgetImpl(widget, SizeMode::Manual);
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::SetWidgetImpl(const std::shared_ptr<Widget> &widget, SizeMode mode)
{
	if (!widget->GetIsAutoSized() and (mode != SizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	if (mWidget)
	{
		SetScrollPosition({0, 0, 0});
		BaseContainer::RemoveWidgetInternal(mWidget);
	}

	mWidget = widget;
	mWidgetInfo = WidgetInfo(mode);

	if (mWidget)
	{
		BaseContainer::AddWidgetInternal(widget);
		SetScrollPosition({0, 0, 0});
	}

	UpdateWidgetRules();
	UpdateWidgetSize();
	UpdateSizeSpecs();
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::RemoveWidget(const shared_ptr<Widget> &widget)
{
	if (mWidget == widget)
		SetWidgetImpl(nullptr);
}

template <typename BaseContainer>
typename ScrollableContainer<BaseContainer>::SizeMode ScrollableContainer<BaseContainer>::GetWidgetSizeMode() const
{
	return mWidgetInfo.SizeMode;
}

namespace
{
	bool is_defined(ScrollableContainer<Panel>::SizeMode obj)
	{
		switch (obj)
		{
			case ScrollableContainer<Panel>::SizeMode::Preferred:
			case ScrollableContainer<Panel>::SizeMode::Manual:
				return true;
		}

		return false;
	}

	bool is_defined(ScrollableContainer<Space>::SizeMode obj)
	{
		switch (obj)
		{
			case ScrollableContainer<Space>::SizeMode::Preferred:
			case ScrollableContainer<Space>::SizeMode::Manual:
				return true;
		}

		return false;
	}
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::SetWidgetSizeMode(SizeMode sizeMode)
{
	if (!mWidget)
		throw logic_error("Can not set size mode when there is no Widget.");

	if (sizeMode != SizeMode::Manual && mWidget->GetIsAutoSized())
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	if (!is_defined(sizeMode))
		throw invalid_argument("Invalid enum value.");

	mWidgetInfo.SizeMode = sizeMode;
	UpdateWidgetSize();
}

template <typename BaseContainer>
vec<double, 3> ScrollableContainer<BaseContainer>::GetScrollPosition() const
{
	if (mWidget)
		return -mWidget->GetPosition();
	else
		return { 0, 0, 0 };
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::SetScrollPosition(const vec<double, 3> &scrollPosition)
{
	auto maxOffset = (GetScrollContentSize() - GetScrollWindowSize())/2;
	X(maxOffset) = max(0.0, X(maxOffset));
	Y(maxOffset) = max(0.0, Y(maxOffset));
	Z(maxOffset) = max(0.0, Z(maxOffset));

	auto newScrollPosition = scrollPosition;
	X(newScrollPosition) = clamp(X(newScrollPosition), -X(maxOffset), X(maxOffset));
	Y(newScrollPosition) = clamp(Y(newScrollPosition), -Y(maxOffset), Y(maxOffset));
	Z(newScrollPosition) = clamp(Z(newScrollPosition), -Z(maxOffset), Z(maxOffset));

	const auto oldScrollPosition = GetScrollPosition();

	if (oldScrollPosition != newScrollPosition)
	{
		if (mWidget)
		{
			BaseContainer::SetArrangementPose(mWidget, Pose(-newScrollPosition));

			mScrollPositionChanged(oldScrollPosition, newScrollPosition);
		}
		else
			mScrollPositionChanged(oldScrollPosition, newScrollPosition);
	}
}

template <typename BaseContainer>
vec<double, 3> ScrollableContainer<BaseContainer>::GetScrollWindowSize() const
{
	return BaseContainer::GetSize();
}

template <typename BaseContainer>
vec<double, 3> ScrollableContainer<BaseContainer>::GetScrollContentSize() const
{
	if (mWidget)
		return BaseContainer::GetArrangementSize(mWidget);
	else
		return { 0, 0, 0 };
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	// HACK: Hack to clamp position.
	SetScrollPosition(GetScrollPosition());
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleWidgetSizeSpecsChanged(const shared_ptr<Widget> &widget, const SizeSpecs &oldArrangementSizeSpecs, const SizeSpecs &newArrangementSizeSpecs)
{
	UpdateWidgetSize();
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleWidgetIsAutoSizedChanged(const shared_ptr<Widget> &widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	if (!newIsAutoSized)
		SetWidgetSizeMode(SizeMode::Manual);
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleWidgetMovedOrResized(const shared_ptr<Widget> &widget, const Box &oldArragementBox, const Box &newArrangementBox)
{
	if (oldArragementBox.Size != newArrangementBox.Size)
		UpdateSizeSpecs();
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleWidgetReleased(const shared_ptr<Widget> &widget)
{
	// TODO: Widget should be immovable and non-resizable?
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	const auto &relativeGrab = make_shared<RelativeGrab>(grab, BaseContainer::shared_from_this());

	mGrabs.emplace
	(
		piecewise_construct,
		make_tuple(grab),
		make_tuple
		(
			relativeGrab,
			relativeGrab->AddPoseChangedHandler
			(
				[this, grab](auto &&o, auto &&n)
				{
					HandleGrabMove(grab, o, n);
				}
			)
		)
	);
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	mGrabs.erase(grab);
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleGrabMove(shared_ptr<Grab> grab, const Pose &oldPose, const Pose &newPose)
{
	const auto delta = (newPose.Position - oldPose.Position) / mGrabs.size();

	SetScrollPosition(GetScrollPosition() - delta);
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::UpdateSizeSpecs()
{
	// HACK:
	constexpr bool isPanel = is_same_v<BaseContainer, Panel>;

	constexpr double inf = numeric_limits<double>::infinity();

	SizeSpecs sizeSpecs;

	sizeSpecs.Minimum = { 0, 0, 0 };
	sizeSpecs.Maximum = { inf, inf, inf };

	if (mWidget)
	{
		const SizeMode widgetSizeMode = GetWidgetSizeMode();

		switch (widgetSizeMode)
		{
			case SizeMode::Preferred:
			{
				const auto &widgetPrfSize = BaseContainer::GetPreferredArrangementSize(mWidget);

				X(sizeSpecs.Preferred) = X(widgetPrfSize);
				Y(sizeSpecs.Preferred) = Y(widgetPrfSize);
				Z(sizeSpecs.Preferred) = Z(widgetPrfSize);

				if (isPanel)
					Z(sizeSpecs.Minimum) = Z(widgetPrfSize);
			}
				break;
			case SizeMode::Manual:
			{
				const auto &widgetSize = BaseContainer::GetArrangementSize(mWidget);

				X(sizeSpecs.Preferred) = X(widgetSize);
				Y(sizeSpecs.Preferred) = Y(widgetSize);
				Z(sizeSpecs.Preferred) = Z(widgetSize);

				if (isPanel)
					Z(sizeSpecs.Minimum) = Z(widgetSize);
			}
				break;
		}
	}

	BaseContainer::SetSizeSpecs(sizeSpecs);
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::UpdateWidgetRules()
{
	if (mWidget)
	{
		BaseContainer::SetWidgetProgrammerMovable(mWidget, false);
		BaseContainer::SetWidgetUserMovable(mWidget, false);
		BaseContainer::SetWidgetUserResizableDimensions(mWidget, false, false, false);

		switch (GetWidgetSizeMode())
		{
			case SizeMode::Preferred:
				BaseContainer::SetWidgetProgrammerResizableDimensions(mWidget, false, false, false);
				return;
			case SizeMode::Manual:
				BaseContainer::SetWidgetProgrammerResizableDimensions(mWidget, true, true, true);
				return;
		}

		throw invalid_argument("Internal Unicorn Error: Invalid enum value.");
	}
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::UpdateWidgetSize()
{
	if (mWidget)
	{
		switch (GetWidgetSizeMode())
		{
			case SizeMode::Preferred:
				BaseContainer::SetArrangementSize(mWidget, BaseContainer::GetPreferredArrangementSize(mWidget));
				return;
			case SizeMode::Manual:
				return;
		}

		throw invalid_argument("Internal Unicorn Error: Invalid enum value.");
	}
}

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Containers
{
namespace detail
{
	template class ScrollableContainer<Panel>;
	template class ScrollableContainer<Space>;
}
}
}
}
}
