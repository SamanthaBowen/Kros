#include "LinearContainer.hpp"

#include <stdexcept>

#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Containers/Panel.hpp"
#include "Unicorn/Xr/Widgets/Containers/SpaceContainer.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

template <typename BaseContainer>
LinearContainer<BaseContainer>::WidgetInfo::WidgetInfo
(
	size_t index,
	const ContentAlignment &alignment,
	enum AlongSizeMode alongSizeMode,
	enum AcrossSizeMode acrossSizeMode
) :
	Index(index),
	Alignment(alignment),
	AlongSizeMode(alongSizeMode),
	AcrossSizeMode(acrossSizeMode),
	ReleasedSize(zero_vec<Length, 3>())
{
}

template <typename BaseContainer>
LinearContainer<BaseContainer>::LinearContainer
(
	const utf8 &name,
	ContentDirection direction,
	ContentLinearPosition gravity
) :
	BaseContainer(name),
	mDirection(direction),
	mGravity(gravity)
{
}

template <typename BaseContainer>
LinearContainer<BaseContainer>::~LinearContainer()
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

template <typename BaseContainer>
template <typename WPtr>
void LinearContainer<BaseContainer>::AddWidgetImpl(WPtr widget)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size(), ContentAlignment::Center);
}

template <typename BaseContainer>
template <typename WPtr>
void LinearContainer<BaseContainer>::AddWidgetImpl(WPtr widget, size_t index)
{
	AddWidgetImpl(widget, index, ContentAlignment::Center);
}

template <typename BaseContainer>
template <typename WPtr>
void LinearContainer<BaseContainer>::AddWidgetImpl(WPtr widget, const ContentAlignment &alignment)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size(), alignment);
}

template <typename BaseContainer>
template <typename WPtr>
void LinearContainer<BaseContainer>::AddWidgetImpl
(
	WPtr widget,
	size_t index,
	const ContentAlignment &alignment
)
{
	bool widgetIsAutoSized = widget->GetIsAutoSized();

	AddWidgetImpl
	(
		widget,
		index,
		alignment,
		widgetIsAutoSized ? AlongSizeMode::Preferred : AlongSizeMode::Manual,
		widgetIsAutoSized ? AcrossSizeMode::Max : AcrossSizeMode::Manual
	);
}

template <typename BaseContainer>
template <typename WPtr>
void LinearContainer<BaseContainer>::AddWidgetImpl
(
	WPtr widget,
	AlongSizeMode alongSizeMode,
	AcrossSizeMode acrossSizeMode
)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size(), ContentAlignment::Center, alongSizeMode, acrossSizeMode);
}

template <typename BaseContainer>
template <typename WPtr>
void LinearContainer<BaseContainer>::AddWidgetImpl
(
	WPtr widget,
	const ContentAlignment &alignment,
	AlongSizeMode alongSizeMode,
	AcrossSizeMode acrossSizeMode
)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size(), alignment, alongSizeMode, acrossSizeMode);
}

template <typename BaseContainer>
template <typename WPtr>
void LinearContainer<BaseContainer>::AddWidgetImpl
(
	WPtr widget,
	size_t index,
	const ContentAlignment &alignment,
	AlongSizeMode alongSizeMode,
	AcrossSizeMode acrossSizeMode
)
{
	if
	(
		!widget->GetIsAutoSized() and
		((alongSizeMode != AlongSizeMode::Manual) or (acrossSizeMode != AcrossSizeMode::Manual))
	)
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
			alignment,
			alongSizeMode,
			acrossSizeMode
		)
	);

	auto fixStart = mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index, get_raw(widget)) + 1;

	for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
		++mWidgetInfos.at(*fixItr).Index;

	BaseContainer::AddWidgetInternal(widget);

	UpdateWidgetRules(get_raw(widget));
	UpdateWidgetSize(get_raw(widget));
	UpdateSizeSpecs();
	UpdateAlongMaximizedWidgets();
	UpdatePlacement();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::RemoveWidget(Widget *widget)
{
	if (mWidgetInfos.count(widget))
	{
		size_t index = mWidgetInfos.at(widget).Index;
		auto fixStart = mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index);

		for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
			--mWidgetInfos.at(*fixItr).Index;

		mWidgetInfos.erase(widget);
		BaseContainer::RemoveWidgetInternal(widget);

		UpdateSizeSpecs();
		UpdateAlongMaximizedWidgets();
		UpdatePlacement();
	}
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::RemoveWidget(size_t index)
{
	RemoveWidget(mWidgetsIndexed[index]);
}

template <typename BaseContainer>
inline Widget *LinearContainer<BaseContainer>::GetWidgetByIndex(size_t index) const
{
	return mWidgetsIndexed[index];
}

template <typename BaseContainer>
inline size_t LinearContainer<BaseContainer>::GetIndexOfWidget(Widget *widget) const
{
	return mWidgetInfos.at(widget).Index;
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::SetIndexOfWidget(Widget *widget, size_t index)
{
	size_t index0 = mWidgetInfos.at(widget).Index;
	size_t index1 = index;

	mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index0);
	mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index1, widget);

	for (size_t i = min(index0, index1); i <= max(index0, index1); ++i)
		mWidgetInfos.at(mWidgetsIndexed[i]).Index = i;
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::SetWidgetAlignment(Widget *widget, const ContentAlignment &alignment)
{
	mWidgetInfos.at(widget).Alignment = alignment;
	UpdatePlacement();
}

template <typename BaseContainer>
typename LinearContainer<BaseContainer>::AlongSizeMode LinearContainer<BaseContainer>::GetWidgetAlongSizeMode(Widget *widget) const
{
	return mWidgetInfos.at(widget).AlongSizeMode;
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::SetWidgetAlongSizeMode(Widget *widget, AlongSizeMode alongSizeMode)
{
	if (!widget->GetIsAutoSized() && (alongSizeMode != AlongSizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	mWidgetInfos.at(widget).AlongSizeMode = alongSizeMode;
	UpdateWidgetRules(widget);
	UpdateWidgetSize(widget);
	UpdateAlongMaximizedWidgets();
}

template <typename BaseContainer>
typename LinearContainer<BaseContainer>::AcrossSizeMode LinearContainer<BaseContainer>::GetWidgetAcrossSizeMode(Widget *widget) const
{
	return mWidgetInfos.at(widget).AcrossSizeMode;
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::SetWidgetAcrossSizeMode(Widget *widget, AcrossSizeMode acrossSizeMode)
{
	if (!widget->GetIsAutoSized() && (acrossSizeMode != AcrossSizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	mWidgetInfos.at(widget).AcrossSizeMode = acrossSizeMode;
	UpdateWidgetRules(widget);
	UpdateWidgetSize(widget);
	UpdateAlongMaximizedWidgets();
}

template <typename BaseContainer>
ContentDirection LinearContainer<BaseContainer>::GetDirection() const
{
	return mDirection;
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::SetDirection(ContentDirection direction)
{
	mDirection = direction;
	UpdatePhysicalDirection();
}

template <typename BaseContainer>
Flow::ContentLinearPosition LinearContainer<BaseContainer>::GetGravity() const
{
	return mGravity;
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::SetGravity(Flow::ContentLinearPosition gravity)
{
	mGravity = gravity;
	UpdatePlacement();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	if (oldSize != newSize)
	{
		for (auto &&widgetInfoPair : mWidgetInfos)
			UpdateWidgetSize(widgetInfoPair.first);

		UpdateAlongMaximizedWidgets();
		UpdatePlacement();
	}
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::HandleFlowChanged(const ContentFlow &oldFlow, const ContentFlow &newFlow)
{
	UpdatePhysicalDirection();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::HandleWidgetSizeSpecsChanged(Widget *widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs)
{
	UpdateSizeSpecs();

	UpdateWidgetSize(widget);
	UpdateAlongMaximizedWidgets();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	if (oldIsAutoSized && !newIsAutoSized)
	{
		SetWidgetAlongSizeMode(widget, AlongSizeMode::Manual);
		SetWidgetAcrossSizeMode(widget, AcrossSizeMode::Manual);
	}
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::HandleWidgetMovedOrResized(Widget *widget, const Box &oldBox, const Box &newBox)
{
	if (BaseContainer::GetCompartment(widget)->GetGrabbed())
	{
		// TODO: Update even if not grabbed.
		if (oldBox.Size != newBox.Size)
			UpdateAlongMaximizedWidgets();
	}
	else
		UpdateWidgetReleasedSize(widget, newBox.Size);

	if (oldBox.Pose != newBox.Pose)
		UpdatePlacement();

	/*
	if (BaseContainer::GetCompartment(widget)->GetGrabbed())
	{
		if (oldBox.Size != newBox.Size)
			UpdateAlongMaximizedWidgets();

		UpdatePlacement();
	}
	else
	{
		UpdateWidgetReleasedSize(widget, newBox.Size);
		UpdatePlacement();
	}
	*/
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

template <typename BaseContainer>
void LinearContainer<BaseContainer>::HandleWidgetReleased(Widget *widget)
{
	auto dir = GetDirection().GetUnitVec(BaseContainer::GetFlow());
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

	UpdateWidgetReleasedSize(widget, BaseContainer::GetArrangementSize(widget));
	UpdatePlacement();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::UpdatePlacement()
{
	constexpr auto zeroLength = Length::from_value(0);

	// TODO: Same code for isAnyWidgetGrabbed and NOT isAnyWidgetGrabbed.

	const auto dir = GetDirection().GetUnitVec(BaseContainer::GetFlow());
	multimap<Length, Widget*> widgetsByL;
	bool isAnyWidgetGrabbed = false;

	// Generate ordered list of widgets based on Direction position, accumulate occupied along space, and check if any widget is grabbed.
	Length occupiedLength = zeroLength;
	for (auto &&widget : mWidgetsIndexed)
	{
		widgetsByL.insert(make_pair(cwise_product_sum(dir, widget->GetPosition()), widget));
		occupiedLength += abs(cwise_product_sum(dir, BaseContainer::GetArrangementSize(widget)));

		// Update isAnyWidgetGrabbed.
		if (!isAnyWidgetGrabbed && BaseContainer::GetCompartment(widget)->GetGrabbed())
			isAnyWidgetGrabbed = true;
	}

	const auto &containerSizeHalf = BaseContainer::GetSize()/2;

	// Calculate unoffset position of starting point.
	vec<Length, 3> xyz = double(int8_t(mGravity)) * cwise_product(dir, containerSizeHalf) - (occupiedLength * double(int8_t(mGravity) + 1)/2) * dir;

	if (isAnyWidgetGrabbed)
	{
		Widget *widgetPrevious = nullptr;

		for (auto itr = widgetsByL.begin(); itr != widgetsByL.end(); /* incremented during loop */)
		{
			auto &&widget = itr->second;
			Widget *widgetNext = nullptr;

			if (++itr != widgetsByL.end())
				widgetNext = itr->second;

			// Calcuate unoffset position of current widget.
			const auto widgetArSizeHalf = BaseContainer::GetArrangementSize(widget)/2;
			xyz += cwise_product(dir, widgetArSizeHalf);

			auto ox = Length::from_value(0);
			auto oy = Length::from_value(0);
			auto oz = Length::from_value(0);

			// Calculate position offset if previous widget is grabbed.
			if (widgetPrevious && BaseContainer::GetCompartment(widgetPrevious)->GetGrabbed())
			{
				const auto &wpPos = widgetPrevious->GetPosition();
				const auto wpArSizeHalf = BaseContainer::GetArrangementSize(widgetPrevious)/2;
				auto delta = cwise_product(dir, widgetArSizeHalf + wpArSizeHalf);

				ox += (X(wpArSizeHalf)/X(widgetArSizeHalf)) * OneWayClamp((X(xyz) - X(delta)) - X(wpPos), zeroLength, X(dir));
				oy += (Y(wpArSizeHalf)/Y(widgetArSizeHalf)) * OneWayClamp((Y(xyz) - Y(delta)) - Y(wpPos), zeroLength, Y(dir));
				oz += (Z(wpArSizeHalf)/Z(widgetArSizeHalf)) * OneWayClamp((Z(xyz) - Z(delta)) - Z(wpPos), zeroLength, Z(dir));
			}

			// Calculate position offset if next widget is grabbed.
			if (widgetNext && BaseContainer::GetCompartment(widgetNext)->GetGrabbed())
			{
				const auto &wnPos = widgetNext->GetPosition();
				const auto wnArSizeHalf = BaseContainer::GetArrangementSize(widgetNext)/2;
				auto delta = cwise_product(dir, widgetArSizeHalf + BaseContainer::GetArrangementSize(widgetNext)/2);

				ox += (X(wnArSizeHalf)/X(widgetArSizeHalf)) * OneWayClamp((X(xyz) + X(delta)) - X(wnPos), zeroLength, -X(dir));
				oy += (Y(wnArSizeHalf)/Y(widgetArSizeHalf)) * OneWayClamp((Y(xyz) + Y(delta)) - Y(wnPos), zeroLength, -Y(dir));
				oz += (Z(wnArSizeHalf)/Z(widgetArSizeHalf)) * OneWayClamp((Z(xyz) + Z(delta)) - Z(wnPos), zeroLength, -Z(dir));
			}

			// Apply position offset if current widget is NOT grabbed.
			if (!BaseContainer::GetCompartment(widget)->GetGrabbed())
			{
				vec<double, 3> alignment = mWidgetInfos.at(widget).Alignment.GetXYZ(BaseContainer::GetFlow());
				alignment = cwise_product(alignment, vec<double, 3>{1 - abs(X(dir)), 1 - abs(Y(dir)), 1 - abs(Z(dir))});

				const auto xyzAligned = xyz + cwise_product(alignment, containerSizeHalf - widgetArSizeHalf);

				Box box = Box(Pose(xyzAligned + vec<Length, 3>{ ox, oy, oz }), BaseContainer::GetArrangementSize(widget));
				BaseContainer::Constrict(box);

				BaseContainer::SetArrangementPose(widget, box.Pose);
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
			const auto widgetArSizeHalf = BaseContainer::GetArrangementSize(widget)/2;

			xyz += cwise_product(dir, widgetArSizeHalf);

			vec<double, 3> alignment = mWidgetInfos.at(widget).Alignment.GetXYZ(BaseContainer::GetFlow());
			alignment = cwise_product(alignment, vec<double, 3>{1 - abs(X(dir)), 1 - abs(Y(dir)), 1 - abs(Z(dir))});

			const auto xyzAligned = xyz + cwise_product(alignment, containerSizeHalf - widgetArSizeHalf);

			Box box = Box(Pose(xyzAligned), BaseContainer::GetArrangementSize(widget));
			BaseContainer::Constrict(box);
			BaseContainer::SetArrangementPose(widget, box.Pose);

			xyz += cwise_product(dir, widgetArSizeHalf);
		}
	}
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::UpdatePhysicalDirection()
{
	for (auto &&widgetInfoPair : mWidgetInfos)
		UpdateWidgetSize(widgetInfoPair.first);

	UpdateSizeSpecs();
	UpdateAlongMaximizedWidgets();
	UpdatePlacement();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::UpdateWidgetReleasedSize(Widget *widget, const Size &widgetSize)
{
	auto &widgetInfo = mWidgetInfos.at(widget);

	if (widgetSize != widgetInfo.ReleasedSize)
	{
		const auto &flow = BaseContainer::GetFlow();
		const ContentDirection physicalDirection = GetDirection().GetPhysicalDirection(flow);
		const vec<double, 3> alongVec = physicalDirection.GetPositiveUnitVec(flow);
		const auto acrossVec = vec<double, 3>{ 1, 1, 1 } - alongVec;

		const auto widgetSizeDelta = widgetSize - widgetInfo.ReleasedSize;
		widgetInfo.ReleasedSize = widgetSize;

		if
		(
			((cwise_product(alongVec, widgetSizeDelta) != zero_vec<Length, 3>()) and (widgetInfo.AlongSizeMode != AlongSizeMode::Max)) and
			((cwise_product(acrossVec, widgetSizeDelta) != zero_vec<Length, 3>()) and (widgetInfo.AcrossSizeMode != AcrossSizeMode::Max))
		)
			UpdateSizeSpecs();

		if (cwise_product(alongVec, widgetSizeDelta) != zero_vec<Length, 3>())
		{
			UpdateAlongMaximizedWidgets();
			UpdatePlacement();
		}
	}
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::UpdateAlongMaximizedWidgets()
{
	const auto physicalDirection = GetDirection().GetPhysicalDirection(BaseContainer::GetFlow());

	auto freeSpace = physicalDirection.GetAxisAlignedComponentOf(BaseContainer::GetSize());
	vector<Widget*> autoMaximizedWidgets;
	vector<Widget*> manualMaximizedWidgets;

	// Calculate total free space for auto Maximized widgets and collect list of auto and manual Maximized widgets.
	for (auto &&widgetInfoPair : mWidgetInfos)
	{
		const auto &widget = widgetInfoPair.first;
		const auto &widgetInfo = widgetInfoPair.second;

		switch (widgetInfo.AlongSizeMode)
		{
			case AlongSizeMode::Preferred:
			case AlongSizeMode::Manual:
			{
				const auto &widgetSize = BaseContainer::GetArrangementSize(widget);
				freeSpace -= physicalDirection.GetAxisAlignedComponentOf(widgetSize);
			}
				break;
			case AlongSizeMode::Max:
				autoMaximizedWidgets.push_back(widget);
				break;
			case AlongSizeMode::MaximizedManual:
			{
				const auto &widgetSize = BaseContainer::GetArrangementSize(widget);
				freeSpace -= physicalDirection.GetAxisAlignedComponentOf(widgetSize);

				manualMaximizedWidgets.push_back(widget);
			}
				break;
		}
	}

	// Resize auto maximized widgets.
	{
		Length dividedFreeSpace;

		// Calculate the free space for each auto Maximized widget.
		bool removedAutoMaximizedWidget = true;
		while (removedAutoMaximizedWidget)
		{
			dividedFreeSpace = freeSpace/autoMaximizedWidgets.size();
			removedAutoMaximizedWidget = false;

			for (auto itr = autoMaximizedWidgets.begin(); itr != autoMaximizedWidgets.end(); ++itr)
			{
				const auto widget = *itr;
				auto &widgetInfo = mWidgetInfos.at(widget);

				const auto &widgetMaxSize = BaseContainer::GetMaximumArrangementSize(widget);
				const auto &widgetPrfSize = BaseContainer::GetPreferredArrangementSize(widget);
				const auto widgetMaxSpace = physicalDirection.GetAxisAlignedComponentOf(widgetMaxSize);
				const auto widgetPrfSpace = physicalDirection.GetAxisAlignedComponentOf(widgetPrfSize);

				if (widgetMaxSpace < dividedFreeSpace)
				{
					// Go ahead and handle and remove the widget that would otherwise max out.

					physicalDirection.GetAxisAlignedComponentOf(widgetInfo.ReleasedSize) =
						widgetMaxSpace;
					freeSpace -= widgetMaxSpace;

					autoMaximizedWidgets.erase(itr);
					removedAutoMaximizedWidget = true;
					break;
				}
				else if (dividedFreeSpace < widgetPrfSpace)
				{
					// Go ahead and handle and remove the widget that would otherwise min out.

					physicalDirection.GetAxisAlignedComponentOf(widgetInfo.ReleasedSize) =
						widgetPrfSpace;
					freeSpace -= widgetPrfSpace;

					autoMaximizedWidgets.erase(itr);
					removedAutoMaximizedWidget = true;
					break;
				}
			}
		}

		// Set the size of each remaining auto Maximized widget.
		for (auto itr = autoMaximizedWidgets.begin(); itr != autoMaximizedWidgets.end(); ++itr)
		{
			const auto &widget = *itr;
			auto &widgetInfo = mWidgetInfos.at(widget);

			physicalDirection.GetAxisAlignedComponentOf(widgetInfo.ReleasedSize) =
				dividedFreeSpace;
			freeSpace -= dividedFreeSpace;
		}
	}

	// Resize manual maximized widgets.
	{
		Length dividedManMaxAdjustment;

		// Calculate the adjustment needed for each manual Maximized widget.
		bool removedManualMaximizedWidget = true;
		while (removedManualMaximizedWidget)
		{
			dividedManMaxAdjustment = freeSpace/manualMaximizedWidgets.size();
			removedManualMaximizedWidget = false;

			for (auto itr = manualMaximizedWidgets.begin(); itr != manualMaximizedWidgets.end(); ++itr)
			{
				const auto widget = *itr;
				auto &widgetInfo = mWidgetInfos.at(widget);

				const auto &widgetSize = BaseContainer::GetArrangementSize(widget);
				const auto widgetTargetSpace =
					physicalDirection.GetAxisAlignedComponentOf(widgetSize) +
					dividedManMaxAdjustment;

				const auto &widgetMaxSize = BaseContainer::GetMaximumArrangementSize(widget);
				const auto &widgetPrfSize = BaseContainer::GetPreferredArrangementSize(widget);
				const auto widgetMaxSpace = physicalDirection.GetAxisAlignedComponentOf(widgetMaxSize);
				const auto widgetPrfSpace = physicalDirection.GetAxisAlignedComponentOf(widgetPrfSize);

				if (BaseContainer::GetCompartment(widget)->GetGrabbed())
				{
					// Remove the grabbed widget.

					manualMaximizedWidgets.erase(itr);
					removedManualMaximizedWidget = true;
					break;
				}
				else if (widgetMaxSpace < widgetTargetSpace)
				{
					// Go ahead and handle and remove the widget that would otherwise max out.

					physicalDirection.GetAxisAlignedComponentOf(widgetInfo.ReleasedSize) =
						widgetMaxSpace;
					freeSpace -= widgetMaxSpace;

					manualMaximizedWidgets.erase(itr);
					removedManualMaximizedWidget = true;
					break;
				}
				else if (widgetTargetSpace < widgetPrfSpace)
				{
					// Go ahead and handle and remove the widget that would otherwise min out.

					physicalDirection.GetAxisAlignedComponentOf(widgetInfo.ReleasedSize) =
						widgetPrfSpace;
					freeSpace -= widgetPrfSpace;

					manualMaximizedWidgets.erase(itr);
					removedManualMaximizedWidget = true;
					break;
				}
			}
		}

		// Set the size of each remaining manual maximized widget.
		for (auto itr = manualMaximizedWidgets.begin(); itr != manualMaximizedWidgets.end(); ++itr)
		{
			const auto &widget = *itr;
			auto &widgetInfo = mWidgetInfos.at(widget);

			const auto &widgetSize = BaseContainer::GetArrangementSize(widget);
			const auto widgetTargetSpace =
				physicalDirection.GetAxisAlignedComponentOf(widgetSize) +
				dividedManMaxAdjustment;

			physicalDirection.GetAxisAlignedComponentOf(widgetInfo.ReleasedSize) =
				widgetTargetSpace;
			freeSpace -= widgetTargetSpace;
		}
	}

	// Apply new sizes.
	for (auto &&widgetInfoPair : mWidgetInfos)
	{
		const auto &widget = widgetInfoPair.first;
		const auto &widgetInfo = widgetInfoPair.second;

		switch (widgetInfo.AlongSizeMode)
		{
			case AlongSizeMode::Preferred:
			case AlongSizeMode::Manual:
				break;
			case AlongSizeMode::Max:
			case AlongSizeMode::MaximizedManual:
				if (!BaseContainer::GetCompartment(widget)->GetGrabbed())
					BaseContainer::SetArrangementSize(widget, widgetInfo.ReleasedSize);
				break;
		}
	}
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::UpdateSizeSpecs()
{
	constexpr double inf = numeric_limits<double>::infinity();

	const auto &flow = BaseContainer::GetFlow();
	const ContentDirection physicalDirection = GetDirection().GetPhysicalDirection(flow);
	const auto alongVec = physicalDirection.GetPositiveUnitVec(flow);
	const auto acrossVec = vec<double, 3>{ 1, 1, 1 } - alongVec;

	SizeSpecs sizeSpecs;
	sizeSpecs.Minimum = vec<double, 3>{ 0, 0, 0 } * si::meters;
	sizeSpecs.Preferred = vec<double, 3>{ 0, 0, 0 } * si::meters;
	sizeSpecs.Maximum = vec<double, 3>{ inf, inf, inf } * si::meters;

	for (auto &&widgetInfoPair : mWidgetInfos)
	{
		const auto &widget = widgetInfoPair.first;
		const auto &widgetInfo = widgetInfoPair.second;

		vec<Length, 3> widgetMinPrfSize { 0 * si::meters, 0 * si::meters, 0 * si::meters };

		// Calculate widget "preferred" size.

		switch (widgetInfo.AcrossSizeMode)
		{
			case AcrossSizeMode::Preferred:
			case AcrossSizeMode::Max:
				widgetMinPrfSize += cwise_product(acrossVec, BaseContainer::GetPreferredArrangementSize(widget));
				break;
			case AcrossSizeMode::Manual:
				widgetMinPrfSize += cwise_product(acrossVec, BaseContainer::GetArrangementSize(widget));
				break;
		}

		switch (widgetInfo.AlongSizeMode)
		{
			case AlongSizeMode::Preferred:
			case AlongSizeMode::Max:
			case AlongSizeMode::MaximizedManual:
				widgetMinPrfSize += cwise_product(alongVec, BaseContainer::GetPreferredArrangementSize(widget));
				break;
			case AlongSizeMode::Manual:
				widgetMinPrfSize += cwise_product(alongVec, BaseContainer::GetArrangementSize(widget));
				break;
		}

		// Accumulate size specs.
		switch (physicalDirection.Axis)
		{
			case ContentAxis::X:
				X(sizeSpecs.Minimum) += X(widgetMinPrfSize);
				Y(sizeSpecs.Minimum) = max(Y(sizeSpecs.Minimum), Y(widgetMinPrfSize));
				Z(sizeSpecs.Minimum) = max(Z(sizeSpecs.Minimum), Z(widgetMinPrfSize));
				X(sizeSpecs.Preferred) += X(widgetMinPrfSize);
				Y(sizeSpecs.Preferred) = max(Y(sizeSpecs.Preferred), Y(widgetMinPrfSize));
				Z(sizeSpecs.Preferred) = max(Z(sizeSpecs.Preferred), Z(widgetMinPrfSize));
				break;
			case ContentAxis::Y:
				X(sizeSpecs.Minimum) = max(X(sizeSpecs.Minimum), X(widgetMinPrfSize));
				Y(sizeSpecs.Minimum) += Y(widgetMinPrfSize);
				Z(sizeSpecs.Minimum) = max(Z(sizeSpecs.Minimum), Z(widgetMinPrfSize));
				X(sizeSpecs.Preferred) = max(X(sizeSpecs.Preferred), X(widgetMinPrfSize));
				Y(sizeSpecs.Preferred) += Y(widgetMinPrfSize);
				Z(sizeSpecs.Preferred) = max(Z(sizeSpecs.Preferred), Z(widgetMinPrfSize));
				break;
			case ContentAxis::Z:
				X(sizeSpecs.Minimum) = max(X(sizeSpecs.Minimum), X(widgetMinPrfSize));
				Y(sizeSpecs.Minimum) = max(Y(sizeSpecs.Minimum), Y(widgetMinPrfSize));
				Z(sizeSpecs.Minimum) += Z(widgetMinPrfSize);
				X(sizeSpecs.Preferred) = max(X(sizeSpecs.Preferred), X(widgetMinPrfSize));
				Y(sizeSpecs.Preferred) = max(Y(sizeSpecs.Preferred), Y(widgetMinPrfSize));
				Z(sizeSpecs.Preferred) += Z(widgetMinPrfSize);
				break;
			case ContentAxis::LogicalPrimary:
			case ContentAxis::LogicalSecondary:
			case ContentAxis::LogicalTertiary:
				// TODO: Assert Fail
				break;
		}
	}

	BaseContainer::SetSizeSpecs(sizeSpecs);
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::UpdateWidgetRules(Widget *widget)
{
	const auto &widgetInfo = mWidgetInfos.at(widget);

	BaseContainer::SetWidgetProgrammerMovable(widget, false);
	BaseContainer::SetWidgetUserMovable(widget, true);

	vec<bool, 3> resizableDimensions { false, false, false };
	const auto alongMask = GetDirection().GetPositiveMaskVec(BaseContainer::GetFlow());
	const auto acrossMask = cwise_not(alongMask);

	switch (widgetInfo.AcrossSizeMode)
	{
		case AcrossSizeMode::Preferred:
		case AcrossSizeMode::Max:
			break;
		case AcrossSizeMode::Manual:
			resizableDimensions = cwise_or(resizableDimensions, acrossMask);
			break;
	}

	switch (widgetInfo.AlongSizeMode)
	{
		case AlongSizeMode::Preferred:
		case AlongSizeMode::Max:
			break;
		case AlongSizeMode::MaximizedManual:
		case AlongSizeMode::Manual:
			resizableDimensions = cwise_or(resizableDimensions, alongMask);
			break;
	}

	BaseContainer::SetWidgetProgrammerResizableDimensions(widget, resizableDimensions);
	BaseContainer::SetWidgetUserResizableDimensions(widget, resizableDimensions);
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::UpdateWidgetSize(Widget *widget)
{
	auto &widgetInfo = mWidgetInfos.at(widget);

	vec<Length, 3> widgetSize { 0 * si::meters, 0 * si::meters, 0 * si::meters };

	const auto &flow = BaseContainer::GetFlow();
	const auto alongPhysDir = GetDirection().GetPhysicalDirection(flow);
	const auto alongFactor = alongPhysDir.GetPositiveUnitVec(flow);
	const auto acrossFactor = vec<double, 3>{ 1, 1, 1 } - alongFactor;

	switch (widgetInfo.AcrossSizeMode)
	{
		case AcrossSizeMode::Preferred:
			widgetSize += cwise_product(acrossFactor, BaseContainer::GetPreferredArrangementSize(widget));
			break;
		case AcrossSizeMode::Max:
			widgetSize += cwise_product(acrossFactor, BaseContainer::GetSize());
			break;
		case AcrossSizeMode::Manual:
			// TODO: Constrict Manual Size Mode Widgets too?
			widgetSize += cwise_product(acrossFactor, BaseContainer::GetArrangementSize(widget));
			break;
	}

	switch (widgetInfo.AlongSizeMode)
	{
		case AlongSizeMode::Preferred:
			widgetSize += cwise_product(alongFactor, BaseContainer::GetPreferredArrangementSize(widget));
			break;
		case AlongSizeMode::Max:
		{
			const auto prfSize = alongPhysDir.GetAxisAlignedComponentOf(BaseContainer::GetPreferredArrangementSize(widget));
			const auto curSize = alongPhysDir.GetAxisAlignedComponentOf(BaseContainer::GetArrangementSize(widget));

			// Hopefully, UpdateAlongMaximizedWidgets will be called else where.
			widgetSize += max(prfSize, curSize) * alongFactor;
			break;
		}
		case AlongSizeMode::MaximizedManual:
			widgetSize += cwise_product(alongFactor, BaseContainer::GetArrangementSize(widget));
			break;
		case AlongSizeMode::Manual:
			// TODO: Constrict Manual Size Mode Widgets too??
			widgetSize += cwise_product(alongFactor, BaseContainer::GetArrangementSize(widget));
			break;
	}

	BaseContainer::SetArrangementSize(widget, widgetSize);
}

namespace Unicorn::Xr::Widgets::Containers::detail
{
	template class LinearContainer<Panel>;
	template void LinearContainer<Panel>::AddWidgetImpl<Widget*>(Widget*);
	template void LinearContainer<Panel>::AddWidgetImpl<Widget*>(Widget*, size_t);
	template void LinearContainer<Panel>::AddWidgetImpl<Widget*>(Widget*, const Flow::ContentAlignment &);
	template void LinearContainer<Panel>::AddWidgetImpl<Widget*>(Widget*, size_t, const Flow::ContentAlignment &);
	template void LinearContainer<Panel>::AddWidgetImpl<Widget*>(Widget*, AlongSizeMode, AcrossSizeMode);
	template void LinearContainer<Panel>::AddWidgetImpl<Widget*>(Widget*, const Flow::ContentAlignment &, AlongSizeMode, AcrossSizeMode);
	template void LinearContainer<Panel>::AddWidgetImpl<Widget*>(Widget*, size_t, const Flow::ContentAlignment &, AlongSizeMode, AcrossSizeMode);
	template void LinearContainer<Panel>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &);
	template void LinearContainer<Panel>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, size_t);
	template void LinearContainer<Panel>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, const Flow::ContentAlignment &);
	template void LinearContainer<Panel>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, size_t, const Flow::ContentAlignment &);
	template void LinearContainer<Panel>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, AlongSizeMode, AcrossSizeMode);
	template void LinearContainer<Panel>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, const Flow::ContentAlignment &, AlongSizeMode, AcrossSizeMode);
	template void LinearContainer<Panel>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, size_t, const Flow::ContentAlignment &, AlongSizeMode, AcrossSizeMode);

	template class LinearContainer<SpaceContainer>;
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<Widget*>(Widget*);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<Widget*>(Widget*, size_t);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<Widget*>(Widget*, const Flow::ContentAlignment &);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<Widget*>(Widget*, size_t, const Flow::ContentAlignment &);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<Widget*>(Widget*, AlongSizeMode, AcrossSizeMode);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<Widget*>(Widget*, const Flow::ContentAlignment &, AlongSizeMode, AcrossSizeMode);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<Widget*>(Widget*, size_t, const Flow::ContentAlignment &, AlongSizeMode, AcrossSizeMode);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, size_t);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, const Flow::ContentAlignment &);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, size_t, const Flow::ContentAlignment &);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, AlongSizeMode, AcrossSizeMode);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, const Flow::ContentAlignment &, AlongSizeMode, AcrossSizeMode);
	template void LinearContainer<SpaceContainer>::AddWidgetImpl<const shared_ptr<Widget> &>(const shared_ptr<Widget> &, size_t, const Flow::ContentAlignment &, AlongSizeMode, AcrossSizeMode);
}
