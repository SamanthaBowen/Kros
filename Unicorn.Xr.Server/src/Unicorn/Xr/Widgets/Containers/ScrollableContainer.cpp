#include "ScrollableContainer.hpp"

#include "Unicorn/Xr/Sources/PropertySource.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

inline ScrollableContainer::WidgetInfo::WidgetInfo(enum SizeMode sizeMode) :
	SizeMode(sizeMode)
{
}

inline ScrollableContainer::WidgetInfo::WidgetInfo() :
	WidgetInfo(SizeMode::Preferred)
{
}

namespace
{
	struct Xdim
	{
		static constexpr Layout::Direction Direction = Layout::Direction::Right;
		//static constexpr const char *Name = "X";

		template <typename V> static auto &A(V &&v) { return X(v); }
		template <typename V> static auto A(const V &v) { return X(v); }
	};

	struct Ydim
	{
		static constexpr Layout::Direction Direction = Layout::Direction::Up;
		//static constexpr const char *Name = "Y";

		template <typename V> static auto &A(V &&v) { return Y(v); }
		template <typename V> static auto A(const V &v) { return Y(v); }
	};

	struct Zdim
	{
		static constexpr Layout::Direction Direction = Layout::Direction::Front;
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

template <typename Dim>
shared_ptr<Source<pair<double, double>>> ScrollableContainer::CreateScrollValueSource()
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

template <typename Dim>
shared_ptr<Source<double>> ScrollableContainer::CreateScrollBoundSource(double factor)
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

template <typename Dim>
unique_ptr<RangeSlider> ScrollableContainer::CreateScrollBar()
{
	auto scrollBar =
		make_unique<RangeSlider>
		(
			CreateScrollValueSource<Dim>(),
			CreateScrollBoundSource<Dim>(-1),
			CreateScrollBoundSource<Dim>(1),
			Dim::Direction
		);

	AddChild(scrollBar.get());

	scrollBar->AddSizeSpecsChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			UpdateScrollWindowAndScrollBars();
		}
	);

	return scrollBar;
}

// TODO: Should inner Frame padding be 0. Does it even makes sense to have visible frames for ScrollableContainers?
ScrollableContainer::ScrollableContainer(utf8 name) :
	Container(move(name)),
	mWidget(nullptr),
	mScrollableDimensions({ true, true, true }),
	mScrollPosition({ 0, 0, 0 }),
	mScrollWindowOffset({ 0, 0, 0 }),
	mScrollWindowSize({ 0, 0, 0 }),
	mScrollBarX(CreateScrollBar<Xdim>()),
	mScrollBarY(CreateScrollBar<Ydim>()),
	mScrollBarZ(CreateScrollBar<Zdim>()),
	mScrollWindowBox(AddChildUnowned(make_unique<Parts::InsideOutCube>(Material::Translucent))),
	mScrollBarPVisibility(ScrollBarVisibility::Auto),
	mScrollBarSVisibility(ScrollBarVisibility::Auto),
	mScrollBarTVisibility(ScrollBarVisibility::Auto)
{
	UpdateScrollWindowAndScrollBars();
}

bool ScrollableContainer::GetGrabTargetable() const
{
	// TODO: ScrollableContainer should only snatch grab if the grab started within the Scroll Window.
	return true;
}

void ScrollableContainer::SetWidgetImpl(Widget *widget)
{
	if (widget->GetIsAutoSized())
		SetWidgetImpl(widget, SizeMode::Preferred);
	else
		SetWidgetImpl(widget, SizeMode::Manual);
}

void ScrollableContainer::SetWidgetImpl(const shared_ptr<Widget> &widget)
{
	if (widget->GetIsAutoSized())
		SetWidgetImpl(widget, SizeMode::Preferred);
	else
		SetWidgetImpl(widget, SizeMode::Manual);
}

void ScrollableContainer::SetWidgetImpl(Widget *widget, SizeMode mode)
{
	constexpr auto zeroLength = Length::from_value(0);

	if (!widget->GetIsAutoSized() and (mode != SizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	vec<Length, 3> oldScrollContentSize = zero_vec<Length, 3>();

	if (mWidget)
	{
		mWidget->SetIsClipped(false);
		oldScrollContentSize = GetArrangementSize(mWidget);
		SetScrollPosition({zeroLength, zeroLength, zeroLength});
		RemoveWidgetInternal(mWidget);
	}

	mWidget = widget;
	mWidgetInfo = WidgetInfo(mode);

	if (mWidget)
	{
		AddWidgetInternal(widget);
		SetScrollPosition({zeroLength, zeroLength, zeroLength});
		mScrollContentSizeChanged(oldScrollContentSize, GetArrangementSize(mWidget));

		mWidget->SetClipBoundingBox(Box(Pose(), GetScrollWindowSize()));
		mWidget->SetIsClipped(true);
	}
	else
		mScrollContentSizeChanged(oldScrollContentSize, {zeroLength, zeroLength, zeroLength});

	UpdateWidgetRules();
	UpdateWidgetSize();
	UpdateSizeSpecs();
}

void ScrollableContainer::SetWidgetImpl(const shared_ptr<Widget> &widget, SizeMode mode)
{
	constexpr auto zeroLength = Length::from_value(0);

	if (!widget->GetIsAutoSized() and (mode != SizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	vec<Length, 3> oldScrollContentSize = zero_vec<Length, 3>();

	if (mWidget)
	{
		mWidget->SetIsClipped(false);
		oldScrollContentSize = GetArrangementSize(mWidget);
		SetScrollPosition({zeroLength, zeroLength, zeroLength});
		RemoveWidgetInternal(mWidget);
	}

	mWidget = widget.get();
	mWidgetInfo = WidgetInfo(mode);

	if (mWidget)
	{
		AddWidgetInternal(widget);
		SetScrollPosition({zeroLength, zeroLength, zeroLength});
		mScrollContentSizeChanged(oldScrollContentSize, GetArrangementSize(mWidget));

		mWidget->SetClipBoundingBox(Box(Pose(), GetScrollWindowSize()));
		mWidget->SetIsClipped(true);
	}
	else
		mScrollContentSizeChanged(oldScrollContentSize, {zeroLength, zeroLength, zeroLength});

	UpdateWidgetRules();
	UpdateWidgetSize();
	UpdateSizeSpecs();
}

void ScrollableContainer::RemoveWidget(Widget *widget)
{
	if (mWidget == widget)
		SetWidgetImpl(nullptr);
}

ScrollableContainer::SizeMode ScrollableContainer::GetWidgetSizeMode() const
{
	return mWidgetInfo.SizeMode;
}

namespace
{
	bool is_defined(ScrollableContainer::SizeMode obj)
	{
		switch (obj)
		{
			case ScrollableContainer::SizeMode::Preferred:
			case ScrollableContainer::SizeMode::Manual:
				return true;
		}

		return false;
	}
}

void ScrollableContainer::SetWidgetSizeMode(SizeMode sizeMode)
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

vec<bool, 3> ScrollableContainer::GetScrollableDimensions() const
{
	return mScrollableDimensions;
}

void ScrollableContainer::SetScrollableDimensions(vec<bool, 3> scrollableDimensions)
{
	mScrollableDimensions = scrollableDimensions;
	// TODO: Update internal scroll bar visibilities.
	UpdateSizeSpecs();
}

ScrollableContainer::ScrollBarVisibility ScrollableContainer::GetPrimaryScrollBarVisibility() const
{
	return mScrollBarPVisibility;
}

void ScrollableContainer::SetPrimaryScrollBarVisibility(ScrollBarVisibility visibility)
{
	mScrollBarPVisibility = visibility;
	UpdateScrollWindowAndScrollBars();
}

ScrollableContainer::ScrollBarVisibility ScrollableContainer::GetSecondaryScrollBarVisibility() const
{
	return mScrollBarSVisibility;
}

void ScrollableContainer::SetSecondaryScrollBarVisibility(ScrollBarVisibility visibility)
{
	mScrollBarSVisibility = visibility;
	UpdateScrollWindowAndScrollBars();
}

ScrollableContainer::ScrollBarVisibility ScrollableContainer::GetTertiaryScrollBarVisibility() const
{
	return mScrollBarTVisibility;
}

void ScrollableContainer::SetTertiaryScrollBarVisibility(ScrollBarVisibility visibility)
{
	mScrollBarTVisibility = visibility;
	UpdateScrollWindowAndScrollBars();
}

vec<Length, 3> ScrollableContainer::GetScrollPosition() const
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

void ScrollableContainer::SetScrollPosition(const vec<Length, 3> &scrollPosition)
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

vec<Length, 3> ScrollableContainer::GetScrollWindowSize() const
{
	return mScrollWindowSize;
}

vec<Length, 3> ScrollableContainer::GetScrollContentSize() const
{
	if (mWidget)
		return GetArrangementSize(mWidget);
	else
		return zero_vec<Length, 3>();
}

void ScrollableContainer::HandleLayoutFlowChanged(const Layout::Flow &oldFlow, const Layout::Flow &newFlow)
{
	UpdateScrollWindowAndScrollBars();
}

void ScrollableContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	UpdateScrollWindowAndScrollBars();
}

void ScrollableContainer::HandleArrangementBoxChanged(Widget *widget, const Box &oldArragementBox, const Box &newArrangementBox)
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

void ScrollableContainer::HandleArrangementSizeSpecsChanged(Widget *widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs)
{
	UpdateWidgetSize();
}

void ScrollableContainer::HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	if (!newIsAutoSized)
		SetWidgetSizeMode(SizeMode::Manual);
}

void ScrollableContainer::HandleWidgetReleased(Widget *widget)
{
	// TODO: Widget should be immovable and non-resizable?
}

void ScrollableContainer::HandleGrabStarted(const shared_ptr<Grab> &grab)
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

void ScrollableContainer::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	mGrabs.erase(grab);
}

void ScrollableContainer::HandleGrabMove(shared_ptr<Grab> grab, const Pose &oldPose, const Pose &newPose)
{
	const auto delta = (newPose.Position - oldPose.Position) / mGrabs.size();

	SetScrollPosition(GetScrollPosition() - delta);
}

void ScrollableContainer::UpdateSizeSpecs()
{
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
				const auto &widgetPrfSize = GetPreferredArrangementSize(mWidget);

				X(sizeSpecs.Preferred) = X(widgetPrfSize);
				Y(sizeSpecs.Preferred) = Y(widgetPrfSize);
				Z(sizeSpecs.Preferred) = Z(widgetPrfSize);

				if (!X(mScrollableDimensions))
					X(sizeSpecs.Minimum) = X(widgetPrfSize);
				if (!Y(mScrollableDimensions))
					Y(sizeSpecs.Minimum) = Y(widgetPrfSize);
				if (!Z(mScrollableDimensions))
					Z(sizeSpecs.Minimum) = Z(widgetPrfSize);
			}
				break;
			case SizeMode::Manual:
			{
				const auto &widgetSize = GetArrangementSize(mWidget);

				X(sizeSpecs.Preferred) = X(widgetSize);
				Y(sizeSpecs.Preferred) = Y(widgetSize);
				Z(sizeSpecs.Preferred) = Z(widgetSize);

				if (!X(mScrollableDimensions))
					X(sizeSpecs.Minimum) = X(widgetSize);
				if (!Y(mScrollableDimensions))
					Y(sizeSpecs.Minimum) = Y(widgetSize);
				if (!Z(mScrollableDimensions))
					Z(sizeSpecs.Minimum) = Z(widgetSize);
			}
				break;
		}
	}

	SetSizeSpecs(sizeSpecs);
}

void ScrollableContainer::UpdateWidgetPose()
{
	if (mWidget)
		SetArrangementPose(mWidget, Pose(-mScrollPosition + mScrollWindowOffset));
}

template <typename Dim>
bool ScrollableContainer::GetIsScrollBarVisible(ScrollBarVisibility visibility)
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

void ScrollableContainer::UpdateScrollWindowAndScrollBars()
{
	const auto flow = GetLayoutFlow();
	bool hasX;
	bool hasY;
	const bool hasZ = GetIsScrollBarVisible<Zdim>(mScrollBarTVisibility);

	switch (flow.Orientation)
	{
		case Layout::Orientation::Horizontal:
			hasX = GetIsScrollBarVisible<Xdim>(mScrollBarPVisibility);
			hasY = GetIsScrollBarVisible<Ydim>(mScrollBarSVisibility);
			break;
		case Layout::Orientation::Vertical:
			hasX = GetIsScrollBarVisible<Xdim>(mScrollBarSVisibility);
			hasY = GetIsScrollBarVisible<Ydim>(mScrollBarPVisibility);
			break;
		case Layout::Orientation::Auto:
			throw logic_error("Internal Unicorn Error: Calculated Flow with Auto Orientation");
	}

	if (hasX)
		AddChildUnowned(mScrollBarX);
	else
		RemoveChild(mScrollBarX);

	if (hasY)
		AddChildUnowned(mScrollBarY);
	else
		RemoveChild(mScrollBarY);

	if (hasZ)
		AddChildUnowned(mScrollBarZ);
	else
		RemoveChild(mScrollBarZ);

	const auto size = GetSize();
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

void ScrollableContainer::UpdateWidgetRules()
{
	if (mWidget)
	{
		SetWidgetProgrammerMovable(mWidget, false);
		SetWidgetUserMovable(mWidget, false);
		SetWidgetUserResizableDimensions(mWidget, false, false, false);

		switch (GetWidgetSizeMode())
		{
			case SizeMode::Preferred:
				SetWidgetProgrammerResizableDimensions(mWidget, false, false, false);
				return;
			case SizeMode::Manual:
				SetWidgetProgrammerResizableDimensions(mWidget, true, true, true);
				return;
		}

		throw invalid_argument("Internal Unicorn Error: Invalid enum value.");
	}
}

void ScrollableContainer::UpdateWidgetSize()
{
	if (mWidget)
	{
		switch (GetWidgetSizeMode())
		{
			case SizeMode::Preferred:
				SetArrangementSize(mWidget, GetPreferredArrangementSize(mWidget));
				return;
			case SizeMode::Manual:
				return;
		}

		throw invalid_argument("Internal Unicorn Error: Invalid enum value.");
	}
}
