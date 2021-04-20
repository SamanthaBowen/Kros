#include "LinearContainer.hpp"

#include <stdexcept>

#include "Kros/XrUi/Sources/Source.hpp"
#include "Kros/XrUi/Sources/DefaultedSource.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Containers::detail;

LinearContainer::WidgetInfo::WidgetInfo
(
	size_t index,
	const Layout::Alignment &alignment
) :
	Index(index),
	Alignment(alignment),
	ReleasedSize(zero_vec<Length, 3>())
{
}

LinearContainer::LinearContainer
(
	utf8 name,
	DirectionSpec direction,
	LinearGravitySpec gravity
) :
	Container(move(name)),
	mDirectionSpecified(direction),
	mGravitySpecified(gravity),
	mStyleDirectionSwitch
	(
		CreateStylePseudoTagSwitch
		(
			StylePseudoTag::DirectionHorizontal,
			StylePseudoTag::DirectionVertical
		)
	),
	mLayoutConstraintsValid(true),
	mLayoutSizesValid(true),
	mLayoutPlacementsValid(true)
{
	UpdateEffectiveDirection();
}

LinearContainer::LinearContainer
(
	DirectionSpec direction,
	LinearGravitySpec gravity
) :
	LinearContainer("Linear Container", direction, gravity)
{
}

LinearContainer::LinearContainer(LinearGravitySpec gravity) :
	LinearContainer(Styling::DirectionSpec::NextLine, gravity)
{
}

LinearContainer::~LinearContainer()
{
}

void LinearContainer::AddWidgetImpl(Widget *widget, const Layout::Alignment &alignment)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size(), alignment);
}

void LinearContainer::AddWidgetImpl(Widget *widget)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size());
}

void LinearContainer::AddWidgetImpl(Widget *widget, size_t index)
{
	AddWidgetImpl(widget, index, Layout::Alignment::CenterBack);
}

void LinearContainer::AddWidgetImpl(Widget *widget, size_t index, const Layout::Alignment &alignment)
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
			alignment
		)
	);

	auto fixStart = mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index, widget) + 1;

	for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
		++mWidgetInfos.at(*fixItr).Index;

	AddWidgetInternal(widget);

	UpdateWidgetRules(widget);
	InvalidateLayoutConstraints();
}

void LinearContainer::RemoveWidget(Widget *widget)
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

void LinearContainer::RemoveWidget(size_t index)
{
	RemoveWidget(mWidgetsIndexed[index]);
}

inline Widget *LinearContainer::GetWidgetByIndex(size_t index) const
{
	return mWidgetsIndexed[index];
}

inline size_t LinearContainer::GetIndexOfWidget(Widget *widget) const
{
	return mWidgetInfos.at(widget).Index;
}

void LinearContainer::SetIndexOfWidget(Widget *widget, size_t index)
{
	size_t index0 = mWidgetInfos.at(widget).Index;
	size_t index1 = index;

	mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index0);
	mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index1, widget);

	for (size_t i = min(index0, index1); i <= max(index0, index1); ++i)
		mWidgetInfos.at(mWidgetsIndexed[i]).Index = i;

	// TODO: InvalidatePlacement();?
}

void LinearContainer::SetWidgetAlignment(Widget *widget, const Layout::Alignment &alignment)
{
	mWidgetInfos.at(widget).Alignment = alignment;
	InvalidateLayoutPlacements();
}

DirectionSpec LinearContainer::GetSpecifiedDirection() const
{
	return mDirectionSpecified;
}

void LinearContainer::SetSpecifiedDirection(DirectionSpec direction)
{
	const auto oldDirection = exchange(mDirectionSpecified, direction);
	
	OnEffectiveDirectionChanged(oldDirection.Compute(GetEffectiveFlow()), mDirectionSpecified.Compute(GetEffectiveFlow()));
	// TODO: mDirectionSpecifiedChanged(oldDirection, direction);
}

Direction LinearContainer::GetEffectiveDirection() const
{
	return mDirectionSpecified.Compute(GetEffectiveFlow());
}

LinearGravitySpec LinearContainer::GetSpecifiedGravity() const
{
	return mGravitySpecified;
}

void LinearContainer::SetSpecifiedGravity(LinearGravitySpec gravity)
{
	mGravitySpecified = gravity;
	
	// TODO: OnEffectiveGravityChanged
	InvalidateLayoutPlacements();
}

LinearGravity LinearContainer::GetEffectiveGravity() const
{
	return mGravitySpecified.Compute(GetEffectiveDirection().LinearDirection);
}

void LinearContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	if (oldSize != newSize)
		InvalidateLayoutSizes();
}

void LinearContainer::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	OnEffectiveDirectionChanged(mDirectionSpecified.Compute(oldStyle.Flows.GetPreferredFlow()), mDirectionSpecified.Compute(newStyle.Flows.GetPreferredFlow()));
	
	// TODO: OnEffectiveGravityChanged
}

void LinearContainer::HandleArrangementBoxChanged(Widget *widget, const Box &oldBox, const Box &newBox)
{
	if (widget->GetIsBeingDragged())
	{
		if (oldBox != newBox)
			InvalidateLayoutPlacements();
	}
	else
		UpdateWidgetReleasedSize(widget, newBox.Size);
}

void LinearContainer::HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints)
{
	InvalidateLayoutConstraints();
}

void LinearContainer::HandleArrangementSemiresolvedSizeChanged
(
	Widget *widget, const SizeSemiresolved &oldSemiresolvedSize, const SizeSemiresolved &newSemiresolvedSize
)
{
	InvalidateLayoutConstraints();
}

namespace
{
	template <typename L, typename R>
	inline vec<decltype(declval<L>() * declval<R>()), 3> cwise_product(const vec<L, 3> &a, const vec<R, 3> &b)
	{
		return { X(a) * X(b), Y(a) * Y(b), Z(a) * Z(b) };
	}

	template <typename L, typename R>
	inline auto cwise_product_sum(const vec<L, 3> &a, const vec<R, 3> &b)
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

	template <typename T>
	inline T OneWayClamp(T val, T clamp, double dir)
	{
		if (dir == 0)
			return clamp;
		else if (dir < 0)
			return max(val, clamp);
		else
			return min(val, clamp);
	}
}

void LinearContainer::HandleWidgetReleased(Widget *widget)
{
	auto dir = GetEffectiveDirection().GetUnitVec();
	multimap<Length, Widget*> widgetsByL;

	// Generate widget list ordered by Direction position.
	for (auto &&widget : mWidgetsIndexed)
		widgetsByL.insert(make_pair(cwise_product_sum(dir, widget->GetPosition()), widget));

	// Update index of widget based on Direction position.
	size_t i = 0;
	for (auto &&someWidgetPair : widgetsByL)
	{
		auto &&someWidget = someWidgetPair.second;

		if (someWidget == widget)
		{
			SetIndexOfWidget(widget, i);
			break;
		}

		++i;
	}

	UpdateWidgetReleasedSize(widget, GetArrangementSize(widget));
	InvalidateLayoutPlacements();
}

void LinearContainer::UpdateWidgetRules(Widget *widget)
{
	SetWidgetProgrammerMovable(widget, false);
	SetWidgetUserMovable(widget, true);
}

void LinearContainer::InvalidateLayoutConstraints()
{
	if (mLayoutConstraintsValid)
	{
		mLayoutConstraintsValid = false;
		mLayoutSizesValid = false;
		mLayoutPlacementsValid = false;

		UpdateLayoutConstraints();
		mLayoutConstraintsValid = true;
		UpdateLayoutSizes();
		mLayoutSizesValid = true;
		UpdateLayoutPlacements();
		mLayoutPlacementsValid = true;
	}
}

void LinearContainer::InvalidateLayoutSizes()
{
	if (mLayoutSizesValid)
	{
		mLayoutSizesValid = false;
		mLayoutPlacementsValid = false;

		UpdateLayoutSizes();
		mLayoutSizesValid = true;
		UpdateLayoutPlacements();
		mLayoutPlacementsValid = true;
	}
}

void LinearContainer::InvalidateLayoutPlacements()
{
	if (mLayoutPlacementsValid)
	{
		mLayoutPlacementsValid = false;
		UpdateLayoutPlacements();
		mLayoutPlacementsValid = true;
	}
}

void LinearContainer::UpdateLayoutConstraints()
{
	constexpr auto zeroLength = Length::from_value(0);
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	const auto alongAxis = GetEffectiveDirection().Axis;
	const auto acrossAxis = alongAxis.GetComplimentaryAxis();
	const auto depthAxis = Axis::Z;

	mSizeAllocationAlong.Reset();
	mSizeAllocationAcross.Reset();
	mSizeAllocationDepth.Reset();

	vec<Length, 3> sizeMinimum = { zeroLength, zeroLength, zeroLength };
	vec<Length, 3> sizePreferred = { zeroLength, zeroLength, zeroLength };

	for (const auto *widget : mWidgetsIndexed)
	{
		const auto widgetArrangementSizeSemiresolved = widget->GetSemiresolvedArrangementSize();
		const auto widgetArrangementSizeMin = widget->GetMinimumResolvedArrangementSize();
		const auto widgetArrangementSizePrf = widget->GetPreferredResolvedArrangementSize();

		mSizeAllocationAlong.Accumulate(alongAxis(widgetArrangementSizeSemiresolved));
		mSizeAllocationAcross.Accumulate(acrossAxis(widgetArrangementSizeSemiresolved));
		mSizeAllocationDepth.Accumulate(depthAxis(widgetArrangementSizeSemiresolved));

		alongAxis(sizeMinimum) += alongAxis(widgetArrangementSizeMin);
		acrossAxis(sizeMinimum) = max(acrossAxis(sizeMinimum), acrossAxis(widgetArrangementSizeMin));
		depthAxis(sizeMinimum) = max(depthAxis(sizeMinimum), depthAxis(widgetArrangementSizeMin));

		alongAxis(sizePreferred) += alongAxis(widgetArrangementSizePrf);
		acrossAxis(sizePreferred) = max(acrossAxis(sizePreferred), acrossAxis(widgetArrangementSizePrf));
		depthAxis(sizePreferred) = max(depthAxis(sizePreferred), depthAxis(widgetArrangementSizePrf));
	}

	SetSizeConstraints
	(
		sizeMinimum,
		sizePreferred,
		{ infLength, infLength, infLength }
	);
}

void LinearContainer::UpdateLayoutSizes()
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
			throw logic_error("Z-direction Linear Containers not yet supported.");
	}

	Z(containerRatios) = mSizeAllocationDepth.GetContainerRatio(Z(containerSize));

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

void LinearContainer::UpdateLayoutPlacements()
{
	constexpr auto zeroLength = Length::from_value(0);

	// TODO: Same code for isAnyWidgetDragged and NOT isAnyWidgetDragged.

	const auto direction = GetEffectiveDirection();
	const auto dir = direction.GetUnitVec();
	multimap<Length, Widget*> widgetsByL;
	bool isAnyWidgetDragged = false;

	// Generate ordered list of widgets based on Direction position, accumulate occupied along space, and check if any widget is grabbed.
	Length occupiedLength = zeroLength;
	for (auto &&widget : mWidgetsIndexed)
	{
		widgetsByL.insert(make_pair(cwise_product_sum(dir, widget->GetPosition()), widget));
		occupiedLength += abs(cwise_product_sum(dir, GetArrangementSize(widget)));

		// Update isAnyWidgetDragged.
		if (!isAnyWidgetDragged && widget->GetIsBeingDragged())
			isAnyWidgetDragged = true;
	}

	const auto &containerSizeHalf = GetSize()/2;

	const auto gravity = Gravity(direction.Axis, GetEffectiveGravity());
	const auto gravityVec = gravity.GetVector();
	
	// Calculate unoffset position of starting point.
	vec<Length, 3> xyz = cwise_product(gravityVec, containerSizeHalf) - (gravityVec + dir) * occupiedLength/2;

	if (isAnyWidgetDragged)
	{
		Widget *widgetPrevious = nullptr;

		for (auto itr = widgetsByL.begin(); itr != widgetsByL.end(); /* incremented during loop */)
		{
			auto &&widget = itr->second;
			Widget *widgetNext = nullptr;

			if (++itr != widgetsByL.end())
				widgetNext = itr->second;

			// Calcuate unoffset position of current widget.
			const auto widgetArSizeHalf = GetArrangementSize(widget)/2;
			xyz += cwise_product(dir, widgetArSizeHalf);

			auto ox = Length::from_value(0);
			auto oy = Length::from_value(0);
			auto oz = Length::from_value(0);

			// Calculate position offset if previous widget is grabbed.
			if (widgetPrevious && widgetPrevious->GetIsBeingDragged())
			{
				const auto &wpPos = widgetPrevious->GetPosition();
				const auto wpArSizeHalf = GetArrangementSize(widgetPrevious)/2;
				auto delta = cwise_product(dir, widgetArSizeHalf + wpArSizeHalf);

				ox += (X(wpArSizeHalf)/X(widgetArSizeHalf)) * OneWayClamp((X(xyz) - X(delta)) - X(wpPos), zeroLength, X(dir));
				oy += (Y(wpArSizeHalf)/Y(widgetArSizeHalf)) * OneWayClamp((Y(xyz) - Y(delta)) - Y(wpPos), zeroLength, Y(dir));
				oz += (Z(wpArSizeHalf)/Z(widgetArSizeHalf)) * OneWayClamp((Z(xyz) - Z(delta)) - Z(wpPos), zeroLength, Z(dir));
			}

			// Calculate position offset if next widget is grabbed.
			if (widgetNext && widgetNext->GetIsBeingDragged())
			{
				const auto &wnPos = widgetNext->GetPosition();
				const auto wnArSizeHalf = GetArrangementSize(widgetNext)/2;
				auto delta = cwise_product(dir, widgetArSizeHalf + GetArrangementSize(widgetNext)/2);

				ox += (X(wnArSizeHalf)/X(widgetArSizeHalf)) * OneWayClamp((X(xyz) + X(delta)) - X(wnPos), zeroLength, -X(dir));
				oy += (Y(wnArSizeHalf)/Y(widgetArSizeHalf)) * OneWayClamp((Y(xyz) + Y(delta)) - Y(wnPos), zeroLength, -Y(dir));
				oz += (Z(wnArSizeHalf)/Z(widgetArSizeHalf)) * OneWayClamp((Z(xyz) + Z(delta)) - Z(wnPos), zeroLength, -Z(dir));
			}

			// Apply position offset if current widget is NOT grabbed.
			if (!widget->GetIsBeingDragged())
			{
				vec<double, 3> alignment = mWidgetInfos.at(widget).Alignment.GetXYZ(GetEffectiveFlow());
				alignment = cwise_product(alignment, vec<double, 3>{1 - abs(X(dir)), 1 - abs(Y(dir)), 1 - abs(Z(dir))});

				const auto xyzAligned = xyz + cwise_product(alignment, containerSizeHalf - widgetArSizeHalf);

				Box box = Box(Pose(xyzAligned + vec<Length, 3>{ ox, oy, oz }), GetArrangementSize(widget));
				// TODO: We don't need to ConstrictDimensions like in FreeformContainer, right?
				SetArrangementPose(widget, box.Pose);
			}

			// Calcuate unoffset position between current widget and next widget.
			xyz += cwise_product(dir, widgetArSizeHalf);

			widgetPrevious = widget;
		}
	}
	else
	{
		for (size_t i = 0; i < mWidgetsIndexed.size(); ++i)
		{
			auto &&widget = mWidgetsIndexed[i];
			const auto widgetArSizeHalf = GetArrangementSize(widget)/2;

			xyz += cwise_product(dir, widgetArSizeHalf);

			vec<double, 3> alignment = mWidgetInfos.at(widget).Alignment.GetXYZ(GetEffectiveFlow());
			alignment = cwise_product(alignment, vec<double, 3>{1 - abs(X(dir)), 1 - abs(Y(dir)), 1 - abs(Z(dir))});

			const auto xyzAligned = xyz + cwise_product(alignment, containerSizeHalf - widgetArSizeHalf);

			Box box = Box(Pose(xyzAligned), GetArrangementSize(widget));
			SetArrangementPose(widget, box.Pose);

			xyz += cwise_product(dir, widgetArSizeHalf);
		}
	}
}

void LinearContainer::OnEffectiveDirectionChanged(Direction oldDirection, Direction newDirection)
{
	UpdateEffectiveDirection();
	mDirectionEffectiveChanged(oldDirection, newDirection);
}

void LinearContainer::UpdateEffectiveDirection()
{
	// TODO: Bulk Set Flags
	switch (GetEffectiveDirection().Axis)
	{
		case Axis::X:
			mStyleDirectionSwitch.Set(0b01);
			break;
		case Axis::Y:
			mStyleDirectionSwitch.Set(0b10);
			break;
	}
	
	InvalidateLayoutConstraints();
}

void LinearContainer::UpdateWidgetReleasedSize(Widget *widget, const Size &widgetSize)
{
	// TODO: Overhaul widget resizing.

	auto &widgetInfo = mWidgetInfos.at(widget);

	if (widgetSize != widgetInfo.ReleasedSize)
	{
		widgetInfo.ReleasedSize = widgetSize;
	}
}
