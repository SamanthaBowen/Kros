#include "ScrollableContainer.hpp"

#include "Unicorn/Xr/Sources/PropertySource.hpp"

#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Containers/Panel.hpp"
#include "Unicorn/Xr/Widgets/Containers/SpaceContainer.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;
using namespace Unicorn::Xr::Widgets::Features;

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

namespace
{
	struct Xdim
	{
		static constexpr ContentDirection Direction = ContentDirection::Right;
		//static constexpr const char *Name = "X";

		template <typename V> static auto &A(V &&v) { return X(v); }
		template <typename V> static auto A(const V &v) { return X(v); }
	};

	struct Ydim
	{
		static constexpr ContentDirection Direction = ContentDirection::Up;
		//static constexpr const char *Name = "Y";

		template <typename V> static auto &A(V &&v) { return Y(v); }
		template <typename V> static auto A(const V &v) { return Y(v); }
	};

	struct Zdim
	{
		static constexpr ContentDirection Direction = ContentDirection::Front;
		//static constexpr const char *Name = "Z";

		template <typename V> static auto &A(V &&v) { return Z(v); }
		template <typename V> static auto A(const V &v) { return Z(v); }
	};

	using Vec3Range = vec<pair<Length, Length>, 3>;

	Vec3Range ToRange(const vec<Length, 3> &position, const vec<Length, 3> &windowSize)
	{
		const auto windowSizeHalf = windowSize/2;

		return
			{
				pair<Length, Length> { X(position) - X(windowSizeHalf), X(position) + X(windowSizeHalf) },
				pair<Length, Length> { Y(position) - Y(windowSizeHalf), Y(position) + Y(windowSizeHalf) },
				pair<Length, Length> { Z(position) - Z(windowSizeHalf), Z(position) + Z(windowSizeHalf) }
			};
	}

	Vec3Range ClampRange(const Vec3Range &range, const vec<Length, 3> &contentSize)
	{
		const auto contentSizeHalf = contentSize/2;

		return
			{
				pair<Length, Length> { max(-X(contentSizeHalf), X(range).first), min(X(range).second, X(contentSizeHalf)) },
				pair<Length, Length> { max(-Y(contentSizeHalf), Y(range).first), min(Y(range).second, Y(contentSizeHalf)) },
				pair<Length, Length> { max(-Z(contentSizeHalf), Z(range).first), min(Z(range).second, Z(contentSizeHalf)) },
			};
	}
}

template <typename BaseContainer>
template <typename Dim>
shared_ptr<Source<pair<double, double>>> ScrollableContainer<BaseContainer>::CreateScrollValueSource()
{
	return
		make_shared<PropertySource<pair<double, double>>>
		(
			[this]() -> pair<double, double>
			{
				const auto p =
					Dim::A(ClampRange(ToRange(GetScrollPosition(), GetScrollWindowSize()), GetScrollContentSize()));

				return { p.first / si::meters, p.second/ si::meters };
			},
			[this](auto &&newValue)
			{
				vec<Length, 3> pos = GetScrollPosition();
				Dim::A(pos) = ((newValue.second + newValue.first)/2) * si::meters;

				SetScrollPosition(pos);
			},
			[this](auto &&handler)
			{
				return
					mScrollRangeChanged.connect
					(
						[handler { std::move(handler) }](auto &&o, auto &&n)
						{
							const pair<double, double> oRaw =
								{ Dim::A(o).first / si::meters, Dim::A(o).second / si::meters };
							const pair<double, double> nRaw =
								{ Dim::A(n).first / si::meters, Dim::A(n).second / si::meters };

							handler(oRaw, nRaw);
						}
					);
			}
		);
}

template <typename BaseContainer>
template <typename Dim>
shared_ptr<Source<double>> ScrollableContainer<BaseContainer>::CreateScrollBoundSource(double factor)
{
	return
		make_shared<PropertySource<double>>
		(
			[this, factor]()
			{
				return
					(factor * Dim::A(GetScrollContentSize())/2)
						/ si::meters;
			},
			nullptr,
			[this, factor](auto &&handler)
			{
				return
					mScrollContentSizeChanged.connect
					(
						[handler { std::move(handler) }, factor](auto &&o, auto &&n)
						{
							handler
							(
								(factor * Dim::A(o)/2) / si::meters,
								(factor * Dim::A(n)/2) / si::meters
							);
						}
					);
			}
		);
}

template <typename BaseContainer>
template <typename Dim>
unique_ptr<RangeSlider> ScrollableContainer<BaseContainer>::CreateScrollBar()
{
	auto scrollBar =
		make_unique<RangeSlider>
		(
			CreateScrollValueSource<Dim>(),
			CreateScrollBoundSource<Dim>(-1),
			CreateScrollBoundSource<Dim>(1),
			Dim::Direction
		);

	BaseContainer::AddChild(scrollBar.get());

	scrollBar->AddSizeSpecsChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			UpdateScrollWindowAndScrollBars();
		}
	);

	return scrollBar;
}

template <typename BaseContainer>
ScrollableContainer<BaseContainer>::ScrollableContainer(const utf8 &name) :
	BaseContainer(name),
	mWidget(nullptr),
	mScrollPosition({ 0, 0, 0 }),
	mScrollWindowOffset({ 0, 0, 0 }),
	mScrollWindowSize({ 0, 0, 0 }),
	mScrollBarX(CreateScrollBar<Xdim>()),
	mScrollBarY(CreateScrollBar<Ydim>()),
	mScrollBarZ(CreateScrollBar<Zdim>()),
	mScrollWindowBox(BaseContainer::AddChildUnowned(make_unique<Parts::InsideOutCube>(Material::Inert))),
	mScrollBarPVisibility(ScrollBarVisibility::Auto),
	mScrollBarSVisibility(ScrollBarVisibility::Auto),
	mScrollBarTVisibility(ScrollBarVisibility::Auto)
{
	UpdateScrollWindowAndScrollBars();
}

template <typename BaseContainer>
bool ScrollableContainer<BaseContainer>::GetGrabTargetable() const
{
	// TODO: ScrollableContainer should only snatch grab if the grab started within the Scroll Window.
	return true;
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::SetWidgetImpl(Widget *widget)
{
	if (widget->GetIsAutoSized())
		SetWidgetImpl(widget, SizeMode::Preferred);
	else
		SetWidgetImpl(widget, SizeMode::Manual);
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
void ScrollableContainer<BaseContainer>::SetWidgetImpl(Widget *widget, SizeMode mode)
{
	constexpr auto zeroLength = Length::from_value(0);

	if (!widget->GetIsAutoSized() and (mode != SizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	vec<Length, 3> oldScrollContentSize = zero_vec<Length, 3>();

	if (mWidget)
	{
		mWidget->SetIsClipped(false);
		oldScrollContentSize = BaseContainer::GetArrangementSize(mWidget);
		SetScrollPosition({zeroLength, zeroLength, zeroLength});
		BaseContainer::RemoveWidgetInternal(mWidget);
	}

	mWidget = widget;
	mWidgetInfo = WidgetInfo(mode);

	if (mWidget)
	{
		BaseContainer::AddWidgetInternal(widget);
		SetScrollPosition({zeroLength, zeroLength, zeroLength});
		mScrollContentSizeChanged(oldScrollContentSize, BaseContainer::GetArrangementSize(mWidget));

		mWidget->SetClipBoundingBox(Box(Pose(), GetScrollWindowSize()));
		mWidget->SetIsClipped(true);
	}
	else
		mScrollContentSizeChanged(oldScrollContentSize, {zeroLength, zeroLength, zeroLength});

	UpdateWidgetRules();
	UpdateWidgetSize();
	UpdateSizeSpecs();
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::SetWidgetImpl(const std::shared_ptr<Widget> &widget, SizeMode mode)
{
	constexpr auto zeroLength = Length::from_value(0);

	if (!widget->GetIsAutoSized() and (mode != SizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	vec<Length, 3> oldScrollContentSize = zero_vec<Length, 3>();

	if (mWidget)
	{
		mWidget->SetIsClipped(false);
		oldScrollContentSize = BaseContainer::GetArrangementSize(mWidget);
		SetScrollPosition({zeroLength, zeroLength, zeroLength});
		BaseContainer::RemoveWidgetInternal(mWidget);
	}

	mWidget = widget.get();
	mWidgetInfo = WidgetInfo(mode);

	if (mWidget)
	{
		BaseContainer::AddWidgetInternal(widget);
		SetScrollPosition({zeroLength, zeroLength, zeroLength});
		mScrollContentSizeChanged(oldScrollContentSize, BaseContainer::GetArrangementSize(mWidget));

		mWidget->SetClipBoundingBox(Box(Pose(), GetScrollWindowSize()));
		mWidget->SetIsClipped(true);
	}
	else
		mScrollContentSizeChanged(oldScrollContentSize, {zeroLength, zeroLength, zeroLength});

	UpdateWidgetRules();
	UpdateWidgetSize();
	UpdateSizeSpecs();
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::RemoveWidget(Widget *widget)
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

	bool is_defined(ScrollableContainer<SpaceContainer>::SizeMode obj)
	{
		switch (obj)
		{
			case ScrollableContainer<SpaceContainer>::SizeMode::Preferred:
			case ScrollableContainer<SpaceContainer>::SizeMode::Manual:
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
typename ScrollableContainer<BaseContainer>::ScrollBarVisibility
ScrollableContainer<BaseContainer>::GetPrimaryScrollBarVisibility() const
{
	return mScrollBarPVisibility;
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::SetPrimaryScrollBarVisibility(ScrollBarVisibility visibility)
{
	mScrollBarPVisibility = visibility;
	UpdateScrollWindowAndScrollBars();
}

template <typename BaseContainer>
typename ScrollableContainer<BaseContainer>::ScrollBarVisibility
ScrollableContainer<BaseContainer>::GetSecondaryScrollBarVisibility() const
{
	return mScrollBarSVisibility;
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::SetSecondaryScrollBarVisibility(ScrollBarVisibility visibility)
{
	mScrollBarSVisibility = visibility;
	UpdateScrollWindowAndScrollBars();
}

template <typename BaseContainer>
typename ScrollableContainer<BaseContainer>::ScrollBarVisibility
ScrollableContainer<BaseContainer>::GetTertiaryScrollBarVisibility() const
{
	return mScrollBarTVisibility;
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::SetTertiaryScrollBarVisibility(ScrollBarVisibility visibility)
{
	mScrollBarTVisibility = visibility;
	UpdateScrollWindowAndScrollBars();
}

template <typename BaseContainer>
vec<Length, 3> ScrollableContainer<BaseContainer>::GetScrollPosition() const
{
	return mScrollPosition;
}

namespace
{
	vec<Length, 3> ClampScrollPosition
	(
		const vec<Length, 3> &position,
		const vec<Length, 3> &windowSize,
		const vec<Length, 3> &contentSize
	)
	{
		constexpr auto zeroLength = Length::from_value(0);

		auto maxOffset = (contentSize - windowSize)/2;
		X(maxOffset) = max(zeroLength, X(maxOffset));
		Y(maxOffset) = max(zeroLength, Y(maxOffset));
		Z(maxOffset) = max(zeroLength, Z(maxOffset));

		return
			{
				clamp(X(position), -X(maxOffset), X(maxOffset)),
				clamp(Y(position), -Y(maxOffset), Y(maxOffset)),
				clamp(Z(position), -Z(maxOffset), Z(maxOffset))
			};
	}
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::SetScrollPosition(const vec<Length, 3> &scrollPosition)
{
	const auto scrollWindowSize = GetScrollWindowSize();

	const auto newScrollPosition =
		ClampScrollPosition(scrollPosition, scrollWindowSize, GetScrollContentSize());

	const auto oldScrollPosition = exchange(mScrollPosition, newScrollPosition);

	if (oldScrollPosition != newScrollPosition)
	{
		UpdateWidgetPose();

		mScrollRangeChanged
		(
			ClampRange(ToRange(oldScrollPosition, scrollWindowSize), GetScrollContentSize()),
			ClampRange(ToRange(newScrollPosition, scrollWindowSize), GetScrollContentSize())
		);

		mScrollPositionChanged(oldScrollPosition, newScrollPosition);
	}
}

template <typename BaseContainer>
vec<Length, 3> ScrollableContainer<BaseContainer>::GetScrollWindowSize() const
{
	return mScrollWindowSize;
}

template <typename BaseContainer>
vec<Length, 3> ScrollableContainer<BaseContainer>::GetScrollContentSize() const
{
	if (mWidget)
		return BaseContainer::GetArrangementSize(mWidget);
	else
		return zero_vec<Length, 3>();
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleFlowChanged(const ContentFlow &oldFlow, const ContentFlow &newFlow)
{
	UpdateScrollWindowAndScrollBars();
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	UpdateScrollWindowAndScrollBars();
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleWidgetSizeSpecsChanged(Widget *widget, const SizeSpecs &oldArrangementSizeSpecs, const SizeSpecs &newArrangementSizeSpecs)
{
	UpdateWidgetSize();
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	if (!newIsAutoSized)
		SetWidgetSizeMode(SizeMode::Manual);
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleWidgetMovedOrResized(Widget *widget, const Box &oldArragementBox, const Box &newArrangementBox)
{
	if (oldArragementBox.Pose != newArrangementBox.Pose)
	{
		// TODO: Refactor to UpdateWidgetClipBox.
		if (mWidget)
			mWidget->SetClipBoundingBox(Box(Pose(mScrollPosition), GetScrollWindowSize()));
	}

	if (oldArragementBox.Size != newArrangementBox.Size)
	{
		mScrollContentSizeChanged(oldArragementBox.Size, newArrangementBox.Size);
		UpdateSizeSpecs();
		UpdateScrollWindowAndScrollBars();
	}
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleWidgetReleased(Widget *widget)
{
	// TODO: Widget should be immovable and non-resizable?
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	const auto &relativeGrab = make_shared<RelativeGrab>(grab, this);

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

	constexpr auto zeroLength = Length::from_value(0);
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	SizeSpecs sizeSpecs;

	sizeSpecs.Minimum = { zeroLength, zeroLength, zeroLength };
	sizeSpecs.Maximum = { infLength, infLength, infLength };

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
void ScrollableContainer<BaseContainer>::UpdateWidgetPose()
{
	if (mWidget)
		BaseContainer::SetArrangementPose(mWidget, Pose(-mScrollPosition + mScrollWindowOffset));
}

template <typename BaseContainer>
template <typename Dim>
bool ScrollableContainer<BaseContainer>::GetIsScrollBarVisible(ScrollBarVisibility visibility)
{
	switch (visibility)
	{
		case ScrollBarVisibility::Never:
			return false;
		case ScrollBarVisibility::Auto:
			return Dim::A(GetScrollWindowSize()) < Dim::A(GetScrollContentSize());
		case ScrollBarVisibility::Always:
			return true;
	}
}

template <typename BaseContainer>
void ScrollableContainer<BaseContainer>::UpdateScrollWindowAndScrollBars()
{
	const auto flow = BaseContainer::GetFlow();
	bool hasX;
	bool hasY;
	const bool hasZ = GetIsScrollBarVisible<Zdim>(mScrollBarTVisibility);

	switch (flow.Orientation)
	{
		case ContentOrientation::Horizontal:
			hasX = GetIsScrollBarVisible<Xdim>(mScrollBarPVisibility);
			hasY = GetIsScrollBarVisible<Ydim>(mScrollBarSVisibility);
			break;
		case ContentOrientation::Vertical:
			hasX = GetIsScrollBarVisible<Xdim>(mScrollBarSVisibility);
			hasY = GetIsScrollBarVisible<Ydim>(mScrollBarPVisibility);
			break;
		case ContentOrientation::Auto:
			throw logic_error("Internal Unicorn Error: Calculated Flow with Auto Orientation");
	}

	if (hasX)
		BaseContainer::AddChildUnowned(mScrollBarX);
	else
		BaseContainer::RemoveChild(mScrollBarX);

	if (hasY)
		BaseContainer::AddChildUnowned(mScrollBarY);
	else
		BaseContainer::RemoveChild(mScrollBarY);

	if (hasZ)
		BaseContainer::AddChildUnowned(mScrollBarZ);
	else
		BaseContainer::RemoveChild(mScrollBarZ);

	const auto size = BaseContainer::GetSize();
	const auto horLinearDir = flow.GetHorizontalDirection();
	const auto verLinearDir = flow.GetVerticalDirection();

	if (hasX)
		mScrollBarX->SetSize(mScrollBarX->GetPreferredSize());
	if (hasY)
		mScrollBarY->SetSize(mScrollBarY->GetPreferredSize());
	if (hasZ)
		mScrollBarZ->SetSize(mScrollBarZ->GetPreferredSize());

	vec<Length, 3> scrollBarXSize = zero_vec<Length, 3>();
	vec<Length, 3> scrollBarYSize = zero_vec<Length, 3>();
	vec<Length, 3> scrollBarZSize = zero_vec<Length, 3>();

	if (hasX)
		scrollBarXSize = mScrollBarX->GetSize();
	if (hasY)
		scrollBarYSize = mScrollBarY->GetSize();
	if (hasZ)
		scrollBarZSize = mScrollBarZ->GetSize();

	auto gapX = max(X(scrollBarYSize), X(scrollBarZSize));
	auto gapY = max(Y(scrollBarXSize), Y(scrollBarZSize));
	auto gapZ = max(Z(scrollBarXSize), Z(scrollBarYSize));

	if (hasX)
	{
		const auto scrollBarPrfSize =
			mScrollBarX->GetPreferredSize();

		mScrollBarX->SetSize
		(
			X(size) - gapX,
			Y(scrollBarPrfSize),
			Z(scrollBarPrfSize)
		);

		const auto offset = (size - mScrollBarX->GetSize())/2;

		mScrollBarX->SetPosition
		(
			-int8_t(horLinearDir) * gapX/2,
			int8_t(verLinearDir) * Y(offset),
			Z(offset)
		);
	}

	if (hasY)
	{
		const auto scrollBarPrfSize =
			mScrollBarY->GetPreferredSize();

		mScrollBarY->SetSize
		(
			X(scrollBarPrfSize),
			Y(size) - gapY,
			Z(scrollBarPrfSize)
		);

		const auto offset = (size - mScrollBarY->GetSize())/2;

		mScrollBarY->SetPosition
		(
			int8_t(horLinearDir) * X(offset),
			-int8_t(verLinearDir) * gapY/2,
			Z(offset)
		);
	}

	if (hasZ)
	{
		const auto scrollBarPrfSize =
			mScrollBarZ->GetPreferredSize();

		mScrollBarZ->SetSize
		(
			X(scrollBarPrfSize),
			Y(scrollBarPrfSize),
			Z(size) - gapZ
		);

		const auto offset = (size - mScrollBarZ->GetSize())/2;

		mScrollBarZ->SetPosition
		(
			int8_t(horLinearDir) * X(offset),
			int8_t(verLinearDir) * Y(offset),
			-gapZ/2
		);
	}

	// We don't really need the Z gap.
	mScrollWindowOffset =
		{
			(-int8_t(horLinearDir)*gapX/2),
			(-int8_t(verLinearDir)*gapY/2),
			Length::from_value(0.0) //(-gapZ/2)
		};

	auto newScrollWindowSize = size;

	X(newScrollWindowSize) -= gapX;
	Y(newScrollWindowSize) -= gapY;

	// We don't really need the Z gap.
	//Z(newScrollWindowSize) -= gapZ;

	const auto oldScrollWindowSize = exchange(mScrollWindowSize, newScrollWindowSize);

	if (mWidget)
		mWidget->SetClipBoundingBox(Box(Pose(mScrollPosition), GetScrollWindowSize()));

	const auto newScrollPosition =
		ClampScrollPosition(GetScrollPosition(), GetScrollWindowSize(), GetScrollContentSize());

	const auto oldScrollPosition = exchange(mScrollPosition, newScrollPosition);

	mScrollRangeChanged
	(
		ClampRange(ToRange(oldScrollPosition, oldScrollWindowSize), GetScrollContentSize()),
		ClampRange(ToRange(newScrollPosition, newScrollWindowSize), GetScrollContentSize())
	);

	UpdateWidgetPose();

	if (oldScrollPosition != newScrollPosition)
		mScrollPositionChanged(oldScrollPosition, newScrollPosition);

	mScrollWindowBox->SetPosition(mScrollWindowOffset);
	mScrollWindowBox->SetSize(GetScrollWindowSize());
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

namespace Unicorn::Xr::Widgets::Containers::detail
{
	template class ScrollableContainer<Panel>;
	template class ScrollableContainer<SpaceContainer>;
}
