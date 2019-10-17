#include "LinearContainer.hpp"

#include <stdexcept>

#include "Unicorn/Xr/Sources/Source.hpp"
#include "Unicorn/Xr/Sources/DefaultedSource.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

namespace
{
	template <typename T>
	class ReadonlySource :
		public Source<T>
	{
		public:
			virtual bool CanSetValue() const override final				{ return false; }
			virtual void SetValue(const T &value) override final		{ throw logic_error("Read-only Source"); }
			virtual bool TrySetValue(const T &value) override final		{ return false; }
	};
}

namespace Unicorn::Xr::Widgets::Containers::detail
{
	class DefaultFramePaddingSource :
		public ReadonlySource<Layout::BoxThicknessSpec>
	{
		public:
			DefaultFramePaddingSource() = delete;
			DefaultFramePaddingSource(const DefaultFramePaddingSource &other) = delete;
			DefaultFramePaddingSource(DefaultFramePaddingSource &&other) = delete;
			
			DefaultFramePaddingSource(LinearContainer *linearContainer);
			
			virtual bool CanGetValue() const override;
			virtual const Layout::BoxThicknessSpec GetValue() const override;
			virtual const optional<Layout::BoxThicknessSpec> TryGetValue() const override;
			virtual boost::signals2::connection AddValueChangedHandler(const typename Source<Layout::BoxThicknessSpec>::ValueChangedHandler &handler) override;
		private:
			LinearContainer *mContainer;
			boost::signals2::signal<void (const optional<Layout::BoxThicknessSpec> &oldValueOpt, const optional<Layout::BoxThicknessSpec> &newValueOpt)> mValueChanged;
			boost::signals2::scoped_connection mContainerDestroyedConnection;
			boost::signals2::scoped_connection mThemeChangedConnection;
			boost::signals2::scoped_connection mLayoutFlowChangedConnection;
			boost::signals2::scoped_connection mDirectionChangedConnection;
	};
	
	DefaultFramePaddingSource::DefaultFramePaddingSource(LinearContainer *linearContainer) :
		mContainer(linearContainer)
	{
		mContainerDestroyedConnection =
			mContainer->AddDestroyedHandler
			(
				[this]()
				{
					mContainer = nullptr;
					// TODO: Previous Value
					mValueChanged(nullopt, nullopt);
				}
			);
		
		mThemeChangedConnection = mContainer->AddThemeChangedHandler([this]() { mValueChanged(nullopt, TryGetValue()); });
		mLayoutFlowChangedConnection = mContainer->AddLayoutFlowChangedHandler([this](const auto, const auto) { mValueChanged(nullopt, TryGetValue()); });
		mDirectionChangedConnection = mContainer->AddDirectionChangedHandler([this](const auto, const auto) { mValueChanged(nullopt, TryGetValue()); });
	}
	
	bool DefaultFramePaddingSource::CanGetValue() const
	{
		return (mContainer != nullptr);
	}
	
	const Layout::BoxThicknessSpec DefaultFramePaddingSource::GetValue() const
	{
		const auto flow = mContainer->GetLayoutFlow();
		const auto direction = mContainer->GetDirection();
		
		switch (flow.GetPhysicalAxis(direction.Axis))
		{
			case Layout::Axis::Y:
			default:
				return mContainer->GetTheme()->GetVerticalLinearContainerFramePadding();
			case Layout::Axis::X:
				return mContainer->GetTheme()->GetHorizontalLinearContainerFramePadding();
		}
	}
	
	const optional<Layout::BoxThicknessSpec> DefaultFramePaddingSource::TryGetValue() const
	{
		if (mContainer)
			return GetValue();
		else
			return nullopt;
	}
	
	boost::signals2::connection DefaultFramePaddingSource::AddValueChangedHandler(const typename Source<Layout::BoxThicknessSpec>::ValueChangedHandler &handler)
	{
		return mValueChanged.connect(handler);
	}
}

LinearContainer::WidgetInfo::WidgetInfo
(
	size_t index,
	const Layout::Alignment &alignment,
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

shared_ptr<Source<Layout::BoxThicknessSpec>> LinearContainer::CreateDefaultDefaultFramePaddingSource()
{
	return make_shared<DefaultedSource<Layout::BoxThicknessSpec>>(make_shared<DefaultFramePaddingSource>(this));
}

LinearContainer::LinearContainer
(
	utf8 name,
	Layout::Direction direction,
	Layout::LinearAlignment gravity
) :
	Container(move(name)),
	mDirection(direction),
	mGravity(gravity),
	mStyleDirectionSwitch
	(
		CreateStylePsuedoTagSwitch
		(
			StylePsuedoTag::DirectionHorizontal,
			StylePsuedoTag::DirectionVertical
		)
	)
{
	mDefaultFramePaddingSource->SetInnerSource(CreateDefaultDefaultFramePaddingSource());
	
	UpdatePhysicalDirection();
}

LinearContainer::LinearContainer
(
	Layout::Direction direction,
	Layout::LinearAlignment gravity
) :
	LinearContainer("Linear Container", direction, gravity)
{
}

LinearContainer::~LinearContainer()
{
}

void LinearContainer::AddWidgetImpl(Widget *widget, const Layout::Alignment &alignment)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size(), alignment);
}

void LinearContainer::AddWidgetImpl
(
	Widget *widget, size_t index, const Layout::Alignment &alignment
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

void LinearContainer::AddWidgetImpl
(
	Widget *widget,
	AlongSizeMode alongSizeMode,
	AcrossSizeMode acrossSizeMode
)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size(), Layout::Alignment::CenterBack, alongSizeMode, acrossSizeMode);
}

void LinearContainer::AddWidgetImpl
(
	Widget *widget,
	const Layout::Alignment &alignment,
	AlongSizeMode alongSizeMode,
	AcrossSizeMode acrossSizeMode
)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size(), alignment, alongSizeMode, acrossSizeMode);
}

void LinearContainer::AddWidgetImpl
(
	Widget *widget,
	size_t index,
	const Layout::Alignment &alignment,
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
		forward_as_tuple(widget),
		forward_as_tuple
		(
			index,
			alignment,
			alongSizeMode,
			acrossSizeMode
		)
	);

	auto fixStart = mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index, widget) + 1;

	for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
		++mWidgetInfos.at(*fixItr).Index;

	AddWidgetInternal(widget);

	UpdateWidgetRules(widget);
	UpdateWidgetSize(widget);
	UpdateSizeConstraints();
	UpdateAlongMaximizedWidgets();
	UpdatePlacement();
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

		UpdateSizeConstraints();
		UpdateAlongMaximizedWidgets();
		UpdatePlacement();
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
}

void LinearContainer::SetWidgetAlignment(Widget *widget, const Layout::Alignment &alignment)
{
	mWidgetInfos.at(widget).Alignment = alignment;
	UpdatePlacement();
}

typename LinearContainer::AlongSizeMode LinearContainer::GetWidgetAlongSizeMode(Widget *widget) const
{
	return mWidgetInfos.at(widget).AlongSizeMode;
}

void LinearContainer::SetWidgetAlongSizeMode(Widget *widget, AlongSizeMode alongSizeMode)
{
	if (!widget->GetIsAutoSized() && (alongSizeMode != AlongSizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	mWidgetInfos.at(widget).AlongSizeMode = alongSizeMode;
	UpdateWidgetRules(widget);
	UpdateWidgetSize(widget);
	UpdateAlongMaximizedWidgets();
}

typename LinearContainer::AcrossSizeMode LinearContainer::GetWidgetAcrossSizeMode(Widget *widget) const
{
	return mWidgetInfos.at(widget).AcrossSizeMode;
}

void LinearContainer::SetWidgetAcrossSizeMode(Widget *widget, AcrossSizeMode acrossSizeMode)
{
	if (!widget->GetIsAutoSized() && (acrossSizeMode != AcrossSizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	mWidgetInfos.at(widget).AcrossSizeMode = acrossSizeMode;
	UpdateWidgetRules(widget);
	UpdateWidgetSize(widget);
	UpdateAlongMaximizedWidgets();
}

Layout::Direction LinearContainer::GetDirection() const
{
	return mDirection;
}

void LinearContainer::SetDirection(Layout::Direction direction)
{
	const auto oldDirection = exchange(mDirection, direction);
	UpdatePhysicalDirection();
	mDirectionChanged(oldDirection, direction);
}

Layout::Direction LinearContainer::GetEffectiveDirection() const
{
	return mDirection.GetPhysicalDirection(GetLayoutFlow());
}

Layout::LinearAlignment LinearContainer::GetGravity() const
{
	return mGravity;
}

void LinearContainer::SetGravity(Layout::LinearAlignment gravity)
{
	mGravity = gravity;
	UpdatePlacement();
}

void LinearContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	if (oldSize != newSize)
	{
		for (auto &&widgetInfoPair : mWidgetInfos)
			UpdateWidgetSize(widgetInfoPair.first);

		UpdateAlongMaximizedWidgets();
		UpdatePlacement();
	}
}

void LinearContainer::HandleLayoutFlowChanged(const Layout::Flow &oldFlow, const Layout::Flow &newFlow)
{
	UpdatePhysicalDirection();
}

void LinearContainer::HandleArrangementBoxChanged(Widget *widget, const Box &oldBox, const Box &newBox)
{
	if (GetCompartment(widget)->GetGrabbed())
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
	if (GetCompartment(widget)->GetGrabbed())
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

void LinearContainer::HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints)
{
	UpdateSizeConstraints();

	UpdateWidgetSize(widget);
	UpdateAlongMaximizedWidgets();
}

void LinearContainer::HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	if (oldIsAutoSized && !newIsAutoSized)
	{
		SetWidgetAlongSizeMode(widget, AlongSizeMode::Manual);
		SetWidgetAcrossSizeMode(widget, AcrossSizeMode::Manual);
	}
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
	auto dir = GetDirection().GetUnitVec(GetLayoutFlow());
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
	UpdatePlacement();
}

void LinearContainer::UpdatePlacement()
{
	constexpr auto zeroLength = Length::from_value(0);

	// TODO: Same code for isAnyWidgetGrabbed and NOT isAnyWidgetGrabbed.

	const auto dir = GetDirection().GetUnitVec(GetLayoutFlow());
	multimap<Length, Widget*> widgetsByL;
	bool isAnyWidgetGrabbed = false;

	// Generate ordered list of widgets based on Direction position, accumulate occupied along space, and check if any widget is grabbed.
	Length occupiedLength = zeroLength;
	for (auto &&widget : mWidgetsIndexed)
	{
		widgetsByL.insert(make_pair(cwise_product_sum(dir, widget->GetPosition()), widget));
		occupiedLength += abs(cwise_product_sum(dir, GetArrangementSize(widget)));

		// Update isAnyWidgetGrabbed.
		if (!isAnyWidgetGrabbed && GetCompartment(widget)->GetGrabbed())
			isAnyWidgetGrabbed = true;
	}

	const auto &containerSizeHalf = GetSize()/2;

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
			const auto widgetArSizeHalf = GetArrangementSize(widget)/2;
			xyz += cwise_product(dir, widgetArSizeHalf);

			auto ox = Length::from_value(0);
			auto oy = Length::from_value(0);
			auto oz = Length::from_value(0);

			// Calculate position offset if previous widget is grabbed.
			if (widgetPrevious && GetCompartment(widgetPrevious)->GetGrabbed())
			{
				const auto &wpPos = widgetPrevious->GetPosition();
				const auto wpArSizeHalf = GetArrangementSize(widgetPrevious)/2;
				auto delta = cwise_product(dir, widgetArSizeHalf + wpArSizeHalf);

				ox += (X(wpArSizeHalf)/X(widgetArSizeHalf)) * OneWayClamp((X(xyz) - X(delta)) - X(wpPos), zeroLength, X(dir));
				oy += (Y(wpArSizeHalf)/Y(widgetArSizeHalf)) * OneWayClamp((Y(xyz) - Y(delta)) - Y(wpPos), zeroLength, Y(dir));
				oz += (Z(wpArSizeHalf)/Z(widgetArSizeHalf)) * OneWayClamp((Z(xyz) - Z(delta)) - Z(wpPos), zeroLength, Z(dir));
			}

			// Calculate position offset if next widget is grabbed.
			if (widgetNext && GetCompartment(widgetNext)->GetGrabbed())
			{
				const auto &wnPos = widgetNext->GetPosition();
				const auto wnArSizeHalf = GetArrangementSize(widgetNext)/2;
				auto delta = cwise_product(dir, widgetArSizeHalf + GetArrangementSize(widgetNext)/2);

				ox += (X(wnArSizeHalf)/X(widgetArSizeHalf)) * OneWayClamp((X(xyz) + X(delta)) - X(wnPos), zeroLength, -X(dir));
				oy += (Y(wnArSizeHalf)/Y(widgetArSizeHalf)) * OneWayClamp((Y(xyz) + Y(delta)) - Y(wnPos), zeroLength, -Y(dir));
				oz += (Z(wnArSizeHalf)/Z(widgetArSizeHalf)) * OneWayClamp((Z(xyz) + Z(delta)) - Z(wnPos), zeroLength, -Z(dir));
			}

			// Apply position offset if current widget is NOT grabbed.
			if (!GetCompartment(widget)->GetGrabbed())
			{
				vec<double, 3> alignment = mWidgetInfos.at(widget).Alignment.GetXYZ(GetLayoutFlow());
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

			vec<double, 3> alignment = mWidgetInfos.at(widget).Alignment.GetXYZ(GetLayoutFlow());
			alignment = cwise_product(alignment, vec<double, 3>{1 - abs(X(dir)), 1 - abs(Y(dir)), 1 - abs(Z(dir))});

			const auto xyzAligned = xyz + cwise_product(alignment, containerSizeHalf - widgetArSizeHalf);

			Box box = Box(Pose(xyzAligned), GetArrangementSize(widget));
			// TODO: We don't need to ConstrictDimensions like in FreeformContainer, right?
			SetArrangementPose(widget, box.Pose);

			xyz += cwise_product(dir, widgetArSizeHalf);
		}
	}
}

void LinearContainer::UpdatePhysicalDirection()
{
	// TODO: Bulk Set Flags
	switch (GetEffectiveDirection().Axis)
	{
		case Layout::Axis::X:
			mStyleDirectionSwitch.Set(0b01);
			break;
		case Layout::Axis::Y:
			mStyleDirectionSwitch.Set(0b10);
			break;
	}
	
	for (auto &&widgetInfoPair : mWidgetInfos)
		UpdateWidgetSize(widgetInfoPair.first);

	UpdateSizeConstraints();
	UpdateAlongMaximizedWidgets();
	UpdatePlacement();
}

void LinearContainer::UpdateWidgetReleasedSize(Widget *widget, const Size &widgetSize)
{
	auto &widgetInfo = mWidgetInfos.at(widget);

	if (widgetSize != widgetInfo.ReleasedSize)
	{
		const auto &flow = GetLayoutFlow();
		const Layout::Direction physicalDirection = GetDirection().GetPhysicalDirection(flow);
		const vec<double, 3> alongVec = physicalDirection.GetPositiveUnitVec(flow);
		const auto acrossVec = vec<double, 3>{ 1, 1, 1 } - alongVec;

		const auto widgetSizeDelta = widgetSize - widgetInfo.ReleasedSize;
		widgetInfo.ReleasedSize = widgetSize;

		if
		(
			((cwise_product(alongVec, widgetSizeDelta) != zero_vec<Length, 3>()) and (widgetInfo.AlongSizeMode != AlongSizeMode::Max)) and
			((cwise_product(acrossVec, widgetSizeDelta) != zero_vec<Length, 3>()) and (widgetInfo.AcrossSizeMode != AcrossSizeMode::Max))
		)
			UpdateSizeConstraints();

		if (cwise_product(alongVec, widgetSizeDelta) != zero_vec<Length, 3>())
		{
			UpdateAlongMaximizedWidgets();
			UpdatePlacement();
		}
	}
}

void LinearContainer::UpdateAlongMaximizedWidgets()
{
	const auto physicalDirection = GetDirection().GetPhysicalDirection(GetLayoutFlow());

	auto freeSpace = physicalDirection.GetAxisAlignedComponentOf(GetSize());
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
				const auto &widgetSize = GetArrangementSize(widget);
				freeSpace -= physicalDirection.GetAxisAlignedComponentOf(widgetSize);
			}
				break;
			case AlongSizeMode::Max:
				autoMaximizedWidgets.push_back(widget);
				break;
			case AlongSizeMode::MaximizedManual:
			{
				const auto &widgetSize = GetArrangementSize(widget);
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

				const auto &widgetMaxSize = GetMaximumArrangementSize(widget);
				const auto &widgetPrfSize = GetPreferredArrangementSize(widget);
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

				const auto &widgetSize = GetArrangementSize(widget);
				const auto widgetTargetSpace =
					physicalDirection.GetAxisAlignedComponentOf(widgetSize) +
					dividedManMaxAdjustment;

				const auto &widgetMaxSize = GetMaximumArrangementSize(widget);
				const auto &widgetPrfSize = GetPreferredArrangementSize(widget);
				const auto widgetMaxSpace = physicalDirection.GetAxisAlignedComponentOf(widgetMaxSize);
				const auto widgetPrfSpace = physicalDirection.GetAxisAlignedComponentOf(widgetPrfSize);

				if (GetCompartment(widget)->GetGrabbed())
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

			const auto &widgetSize = GetArrangementSize(widget);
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
				if (!GetCompartment(widget)->GetGrabbed())
					SetArrangementSize(widget, widgetInfo.ReleasedSize);
				break;
		}
	}
}

void LinearContainer::UpdateSizeConstraints()
{
	constexpr double inf = numeric_limits<double>::infinity();

	const auto &flow = GetLayoutFlow();
	const Layout::Direction physicalDirection = GetDirection().GetPhysicalDirection(flow);
	const auto alongVec = physicalDirection.GetPositiveUnitVec(flow);
	const auto acrossVec = vec<double, 3>{ 1, 1, 1 } - alongVec;

	SizeConstraints sizeConstraints;
	sizeConstraints.Minimum = vec<double, 3>{ 0, 0, 0 } * si::meters;
	sizeConstraints.Preferred = vec<double, 3>{ 0, 0, 0 } * si::meters;
	sizeConstraints.Maximum = vec<double, 3>{ inf, inf, inf } * si::meters;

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
				widgetMinPrfSize += cwise_product(acrossVec, GetPreferredArrangementSize(widget));
				break;
			case AcrossSizeMode::Manual:
				widgetMinPrfSize += cwise_product(acrossVec, GetArrangementSize(widget));
				break;
		}

		switch (widgetInfo.AlongSizeMode)
		{
			case AlongSizeMode::Preferred:
			case AlongSizeMode::Max:
			case AlongSizeMode::MaximizedManual:
				widgetMinPrfSize += cwise_product(alongVec, GetPreferredArrangementSize(widget));
				break;
			case AlongSizeMode::Manual:
				widgetMinPrfSize += cwise_product(alongVec, GetArrangementSize(widget));
				break;
		}

		// Accumulate size specs.
		switch (physicalDirection.Axis)
		{
			case Layout::Axis::X:
				X(sizeConstraints.Minimum) += X(widgetMinPrfSize);
				Y(sizeConstraints.Minimum) = max(Y(sizeConstraints.Minimum), Y(widgetMinPrfSize));
				Z(sizeConstraints.Minimum) = max(Z(sizeConstraints.Minimum), Z(widgetMinPrfSize));
				X(sizeConstraints.Preferred) += X(widgetMinPrfSize);
				Y(sizeConstraints.Preferred) = max(Y(sizeConstraints.Preferred), Y(widgetMinPrfSize));
				Z(sizeConstraints.Preferred) = max(Z(sizeConstraints.Preferred), Z(widgetMinPrfSize));
				break;
			case Layout::Axis::Y:
				X(sizeConstraints.Minimum) = max(X(sizeConstraints.Minimum), X(widgetMinPrfSize));
				Y(sizeConstraints.Minimum) += Y(widgetMinPrfSize);
				Z(sizeConstraints.Minimum) = max(Z(sizeConstraints.Minimum), Z(widgetMinPrfSize));
				X(sizeConstraints.Preferred) = max(X(sizeConstraints.Preferred), X(widgetMinPrfSize));
				Y(sizeConstraints.Preferred) += Y(widgetMinPrfSize);
				Z(sizeConstraints.Preferred) = max(Z(sizeConstraints.Preferred), Z(widgetMinPrfSize));
				break;
			case Layout::Axis::Z:
				X(sizeConstraints.Minimum) = max(X(sizeConstraints.Minimum), X(widgetMinPrfSize));
				Y(sizeConstraints.Minimum) = max(Y(sizeConstraints.Minimum), Y(widgetMinPrfSize));
				Z(sizeConstraints.Minimum) += Z(widgetMinPrfSize);
				X(sizeConstraints.Preferred) = max(X(sizeConstraints.Preferred), X(widgetMinPrfSize));
				Y(sizeConstraints.Preferred) = max(Y(sizeConstraints.Preferred), Y(widgetMinPrfSize));
				Z(sizeConstraints.Preferred) += Z(widgetMinPrfSize);
				break;
			case Layout::Axis::LogicalPrimary:
			case Layout::Axis::LogicalSecondary:
			case Layout::Axis::LogicalTertiary:
				// TODO: Assert Fail
				break;
		}
	}

	SetSizeConstraints(sizeConstraints);
}

void LinearContainer::UpdateWidgetRules(Widget *widget)
{
	const auto &widgetInfo = mWidgetInfos.at(widget);

	SetWidgetProgrammerMovable(widget, false);
	SetWidgetUserMovable(widget, true);

	vec<bool, 3> resizableDimensions { false, false, false };
	const auto alongMask = GetDirection().GetPositiveMaskVec(GetLayoutFlow());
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

	SetWidgetProgrammerResizableDimensions(widget, resizableDimensions);
	SetWidgetUserResizableDimensions(widget, resizableDimensions);
}

void LinearContainer::UpdateWidgetSize(Widget *widget)
{
	auto &widgetInfo = mWidgetInfos.at(widget);

	vec<Length, 3> widgetSize { 0 * si::meters, 0 * si::meters, 0 * si::meters };

	const auto &flow = GetLayoutFlow();
	const auto alongPhysDir = GetDirection().GetPhysicalDirection(flow);
	const auto alongFactor = alongPhysDir.GetPositiveUnitVec(flow);
	const auto acrossFactor = vec<double, 3>{ 1, 1, 1 } - alongFactor;

	switch (widgetInfo.AcrossSizeMode)
	{
		case AcrossSizeMode::Preferred:
			widgetSize += cwise_product(acrossFactor, GetPreferredArrangementSize(widget));
			break;
		case AcrossSizeMode::Max:
			widgetSize += cwise_product(acrossFactor, GetSize());
			break;
		case AcrossSizeMode::Manual:
			// TODO: Constrict Manual Size Mode Widgets too?
			widgetSize += cwise_product(acrossFactor, GetArrangementSize(widget));
			break;
	}

	switch (widgetInfo.AlongSizeMode)
	{
		case AlongSizeMode::Preferred:
			widgetSize += cwise_product(alongFactor, GetPreferredArrangementSize(widget));
			break;
		case AlongSizeMode::Max:
		{
			const auto prfSize = alongPhysDir.GetAxisAlignedComponentOf(GetPreferredArrangementSize(widget));
			const auto curSize = alongPhysDir.GetAxisAlignedComponentOf(GetArrangementSize(widget));

			// Hopefully, UpdateAlongMaximizedWidgets will be called else where.
			widgetSize += max(prfSize, curSize) * alongFactor;
			break;
		}
		case AlongSizeMode::MaximizedManual:
			widgetSize += cwise_product(alongFactor, GetArrangementSize(widget));
			break;
		case AlongSizeMode::Manual:
			// TODO: Constrict Manual Size Mode Widgets too??
			widgetSize += cwise_product(alongFactor, GetArrangementSize(widget));
			break;
	}

	SetArrangementSize(widget, widgetSize);
}
