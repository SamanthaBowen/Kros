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

#include "ScrollableContainer.hpp"

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Sources/PropertySource.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils::Geometry;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

namespace
{
	struct Xdim
	{
		static constexpr Direction Direction = Direction::Right;
		//static constexpr const char *Name = "X";

		template <typename V> static auto& A(V&& v) { return X(v); }
		template <typename V> static auto A(const V& v) { return X(v); }
	};

	struct Ydim
	{
		static constexpr Direction Direction = Direction::Up;
		//static constexpr const char *Name = "Y";

		template <typename V> static auto& A(V&& v) { return Y(v); }
		template <typename V> static auto A(const V& v) { return Y(v); }
	};

	struct Zdim
	{
		static constexpr Direction Direction = Direction::Front;
		//static constexpr const char *Name = "Z";

		template <typename V> static auto& A(V&& v) { return Z(v); }
		template <typename V> static auto A(const V& v) { return Z(v); }
	};

	using Vec3Range = Vec<pair<Length, Length>, 3>;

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

	scrollBar->AddSizeConstraintsChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			UpdateScrollWindowAndScrollBars();
		}
	);

	return scrollBar;
}

ScrollableContainer::ScrollableContainer() :
	ScrollableContainer("Scrollable Container")
{
}

// TODO: Should inner Frame padding be 0. Does it even makes sense to have visible frames for ScrollableContainers?
ScrollableContainer::ScrollableContainer(utf8 name) :
	Container(move(name)),
	mWidget(nullptr),
	mScrollableDimensions(true, true, true),
	mScrollPosition({ 0, 0, 0 }),
	mScrollWindowOffset({ 0, 0, 0 }),
	mScrollWindowSize({ 0, 0, 0 }),
	mScrollBarX(CreateScrollBar<Xdim>()),
	mScrollBarY(CreateScrollBar<Ydim>()),
	mScrollBarZ(CreateScrollBar<Zdim>()),
	mScrollWindowBox(AddChildUnowned(make_unique<Parts::InsideOutCube>())),
	mScrollBarPVisibility(ScrollBarVisibility::Auto),
	mScrollBarSVisibility(ScrollBarVisibility::Auto),
	mScrollBarTVisibility(ScrollBarVisibility::Auto)
{
	mScrollBarX->SetSpecifiedStyle(StyleBlock { LayoutStyleSpec { SizeSpec::Auto, BoxThicknessSpec::Zero, BoxThicknessSpec::Zero } });
	mScrollBarY->SetSpecifiedStyle(StyleBlock { LayoutStyleSpec { SizeSpec::Auto, BoxThicknessSpec::Zero, BoxThicknessSpec::Zero } });
	mScrollBarZ->SetSpecifiedStyle(StyleBlock { LayoutStyleSpec { SizeSpec::Auto, BoxThicknessSpec::Zero, BoxThicknessSpec::Zero } });

	UpdateScrollWindowAndScrollBars();
}

bool ScrollableContainer::GetGrabTargetableImpl() const
{
	// TODO: ScrollableContainer should only snatch grab if the grab started within the Scroll Window.
	return true;
}

void ScrollableContainer::SetWidgetImpl(Widget *widget)
{
	constexpr auto zeroLength = Length::from_value(0);

	vec<Length, 3> oldScrollContentSize = zero_vec<Length, 3>();

	if (mWidget)
	{
		mWidget->SetIsClipped(false);
		oldScrollContentSize = GetArrangementSize(mWidget);
		SetScrollPosition({zeroLength, zeroLength, zeroLength});
		RemoveWidgetInternal(mWidget);
	}

	mWidget = widget;

	if (mWidget)
	{
		AddWidgetInternal(widget);
		SetScrollPosition({zeroLength, zeroLength, zeroLength});
		mScrollContentSizeChanged(oldScrollContentSize, GetArrangementSize(mWidget));

		UpdateWidgetClipBox();
		// TODO: Fix Clipping
		//mWidget->SetIsClipped(true);
	}
	else
		mScrollContentSizeChanged(oldScrollContentSize, {zeroLength, zeroLength, zeroLength});

	UpdateWidgetRules();
	UpdateSizeConstraints();
	UpdateWidgetArrangementSize();
}

void ScrollableContainer::RemoveWidget(Widget *widget)
{
	if (mWidget == widget)
		SetWidgetImpl(nullptr);
}

Vec3<bool> ScrollableContainer::GetScrollableDimensions() const
{
	return mScrollableDimensions;
}

void ScrollableContainer::SetScrollableDimensions(Vec3<bool> scrollableDimensions)
{
	mScrollableDimensions = scrollableDimensions;
	// TODO: Update internal scroll bar visibilities.
	UpdateSizeConstraints();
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

void ScrollableContainer::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	mScrollWindowBox->SetMaterial(newStyle.Model.BackgroundMaterial);
	UpdateScrollWindowAndScrollBars();
}

void ScrollableContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	UpdateScrollWindowAndScrollBars();
	UpdateWidgetArrangementSize();
}

void ScrollableContainer::HandleArrangementBoxChanged(Widget *widget, const Box &oldArragementBox, const Box &newArrangementBox)
{
	if (oldArragementBox.Pose != newArrangementBox.Pose)
	{
		if (mWidget)
			UpdateWidgetClipBox();
	}

	if (oldArragementBox.Size != newArrangementBox.Size)
	{
		mScrollContentSizeChanged(oldArragementBox.Size, newArrangementBox.Size);
		UpdateScrollWindowAndScrollBars();
	}
}

void ScrollableContainer::HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints)
{
	UpdateSizeConstraints();
}

void ScrollableContainer::HandleWidgetReleased(Widget *widget)
{
	// TODO: Widget should be movable but non-resizable?
}

void ScrollableContainer::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	const auto &relativeGrab = make_shared<RelativeGrab>(grab, GetSpace());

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
					// HACK: If there is no spatial relation, use default pose.
					HandleGrabMove(grab, o.value_or(Pose()), n.value_or(Pose()));
				}
			)
		)
	);
}

void ScrollableContainer::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	// TODO: Fix bug where scroll position seems to reset when grab is released.
	mGrabs.erase(grab);
}

void ScrollableContainer::HandleGrabMove(shared_ptr<Grab> grab, const Pose &oldPose, const Pose &newPose)
{
	const auto delta = (newPose.Position - oldPose.Position) / mGrabs.size();

	SetScrollPosition(GetScrollPosition() - delta);
}

void ScrollableContainer::UpdateWidgetRules()
{
	if (mWidget)
	{
		SetWidgetProgrammerMovable(mWidget, false);
		SetWidgetUserMovable(mWidget, false);
	}
}

void ScrollableContainer::UpdateSizeConstraints()
{
	constexpr auto zeroLength = Length::from_value(0);
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	SizeConstraints sizeConstraints;

	// TODO: Minimum should have room for scroll bars.
	sizeConstraints.Minimum = { zeroLength, zeroLength, zeroLength };
	sizeConstraints.Maximum = { infLength, infLength, infLength };

	if (mWidget)
		sizeConstraints.Preferred = mWidget->GetMinimumResolvedArrangementSize();
	else
		sizeConstraints.Preferred = { zeroLength, zeroLength, zeroLength };

	SetSizeConstraints(sizeConstraints);
}

void ScrollableContainer::UpdateWidgetArrangementSize()
{
	if (mWidget)
	{
		SetArrangementSize
		(
			mWidget,
			mWidget->GetSemiresolvedArrangementSize().Resolve(GetSize())
		);
	}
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
	const auto flow = GetEffectiveFlow();
	bool hasX;
	bool hasY;
	const bool hasZ = GetIsScrollBarVisible<Zdim>(mScrollBarTVisibility);

	switch (flow.Orientation)
	{
		case Orientation::Horizontal:
			hasX = GetIsScrollBarVisible<Xdim>(mScrollBarPVisibility);
			hasY = GetIsScrollBarVisible<Ydim>(mScrollBarSVisibility);
			break;
		case Orientation::Vertical:
			hasX = GetIsScrollBarVisible<Xdim>(mScrollBarSVisibility);
			hasY = GetIsScrollBarVisible<Ydim>(mScrollBarPVisibility);
			break;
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
	const auto horLinearDir = flow.GetHorizontalLinearDirection();
	const auto verLinearDir = flow.GetVerticalLinearDirection();

	vec<Length, 3> scrollBarXSizePreferred = zero_vec<Length, 3>();
	vec<Length, 3> scrollBarYSizePreferred = zero_vec<Length, 3>();
	vec<Length, 3> scrollBarZSizePreferred = zero_vec<Length, 3>();

	if (hasX)
		scrollBarXSizePreferred = mScrollBarX->GetPreferredSize();
	if (hasY)
		scrollBarYSizePreferred = mScrollBarY->GetPreferredSize();
	if (hasZ)
		scrollBarZSizePreferred = mScrollBarZ->GetPreferredSize();

	auto gapX = max(X(scrollBarYSizePreferred), X(scrollBarZSizePreferred));
	auto gapY = max(Y(scrollBarXSizePreferred), Y(scrollBarZSizePreferred));
	auto gapZ = max(Z(scrollBarXSizePreferred), Z(scrollBarYSizePreferred));

	if (hasX)
	{
		// TODO: Use grid container to layout scroll bars.
		SetArrangementSize
		(
			mScrollBarX.get(),
			{
				X(size) - gapX,
				Y(scrollBarXSizePreferred),
				Z(scrollBarXSizePreferred)
			}
		);

		const auto offset = (size - mScrollBarX->GetSize())/2;

		mScrollBarX->SetPosition
		(
			-int8_t(horLinearDir) * gapX/2,
			int8_t(verLinearDir) * Y(offset),
			-Z(offset)
		);
	}

	if (hasY)
	{
		// TODO: Use grid container to layout scroll bars.
		SetArrangementSize
		(
			mScrollBarY.get(),
			{
				X(scrollBarYSizePreferred),
				Y(size) - gapY,
				Z(scrollBarYSizePreferred)
			}
		);

		const auto offset = (size - mScrollBarY->GetSize())/2;

		mScrollBarY->SetPosition
		(
			int8_t(horLinearDir) * X(offset),
			-int8_t(verLinearDir) * gapY/2,
			-Z(offset)
		);
	}

	if (hasZ)
	{
		// TODO: Use grid container to layout scroll bars.
		SetArrangementSize
		(
			mScrollBarZ.get(),
			{
				X(scrollBarZSizePreferred),
				Y(scrollBarZSizePreferred),
				Z(size) - gapZ
			}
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
		UpdateWidgetClipBox();

	// HACK: This hack makes sure the credit for the sky texture in Simulator is always visible on startup. Ideally there's would be some proper alignment like anchoring going on.

	/*const auto newScrollPosition =
		ClampScrollPosition(GetScrollPosition(), GetScrollWindowSize(), GetScrollContentSize());*/
	auto newScrollPosition = GetScrollContentSize()/2;
	X(newScrollPosition) = -X(newScrollPosition);
	Y(newScrollPosition) = Y(newScrollPosition);
	newScrollPosition = ClampScrollPosition(newScrollPosition, GetScrollWindowSize(), GetScrollContentSize());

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

void ScrollableContainer::UpdateWidgetClipBox()
{
	mWidget->SetClipBoundingBox(Box(Pose(mScrollPosition), GetScrollWindowSize()));
}
