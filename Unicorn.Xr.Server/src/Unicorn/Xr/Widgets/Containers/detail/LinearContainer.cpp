#include "LinearContainer.hpp"

#include <stdexcept>

#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Containers/Panel.hpp"
#include "Unicorn/Xr/Widgets/Containers/Space.hpp"

using namespace std;
using namespace boost::qvm;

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
	enum AcrossSizeMode acrossSizeMode,
	enum AlongSizeMode alongSizeMode
) :
	Index(index),
	Alignment(alignment),
	AcrossSizeMode(acrossSizeMode),
	AlongSizeMode(alongSizeMode)
{
}

template <typename BaseContainer>
LinearContainer<BaseContainer>::LinearContainer(const utf8 &name, ContentDirection direction) :
	BaseContainer(name),
	mDirection(direction),
	mGravity(ContentLinearPosition::Start),
	mAlteringLayout(false)
{
}

template <typename BaseContainer>
LinearContainer<BaseContainer>::~LinearContainer()
{
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::AddWidgetImpl(const std::shared_ptr<Widget> &widget)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size(), ContentAlignment::Center);
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::AddWidgetImpl(const std::shared_ptr<Widget> &widget, size_t index)
{
	AddWidgetImpl(widget, index, ContentAlignment::Center);
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::AddWidgetImpl(const std::shared_ptr<Widget> &widget, const ContentAlignment &alignment)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size(), alignment);
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::AddWidgetImpl(const shared_ptr<Widget> &widget, size_t index, const ContentAlignment &alignment)
{
	if (mWidgetsIndexed.size() < index)
		throw out_of_range("Index must be within [0, size].");

	bool widgetIsAutoSized = widget->GetIsAutoSized();

	mInfosByWidget.emplace
	(
		piecewise_construct,
		forward_as_tuple(widget),
		forward_as_tuple
		(
			index,
			alignment,
			widgetIsAutoSized ? AcrossSizeMode::Max : AcrossSizeMode::Manual,
			widgetIsAutoSized ? AlongSizeMode::Preferred : AlongSizeMode::Manual
		)
	);

	auto fixStart = mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index, widget) + 1;

	for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
		++mInfosByWidget.at(*fixItr).Index;

	BaseContainer::AddWidgetInternal(widget);

	UpdateLayout();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::RemoveWidget(const shared_ptr<Widget> &widget)
{
	if (mInfosByWidget.count(widget))
	{
		size_t index = mInfosByWidget.at(widget).Index;
		auto fixStart = mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index);

		for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
			--mInfosByWidget.at(*fixItr).Index;

		mInfosByWidget.erase(widget);
		BaseContainer::RemoveWidgetInternal(widget);
	}
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::RemoveWidget(size_t index)
{
	RemoveWidget(mWidgetsIndexed[index]);
}

template <typename BaseContainer>
inline shared_ptr<Widget> LinearContainer<BaseContainer>::GetWidgetByIndex(size_t index) const
{
	return mWidgetsIndexed[index];
}

template <typename BaseContainer>
inline size_t LinearContainer<BaseContainer>::GetIndexOfWidget(const shared_ptr<Widget> &widget) const
{
	return mInfosByWidget.at(widget).Index;
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::SetIndexOfWidget(const shared_ptr<Widget> &widget, size_t index)
{
	size_t index0 = mInfosByWidget.at(widget).Index;
	size_t index1 = index;

	mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index0);
	mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index1, widget);

	for (size_t i = min(index0, index1); i <= max(index0, index1); ++i)
		mInfosByWidget.at(mWidgetsIndexed[i]).Index = i;
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::SetWidgetExpand(const shared_ptr<Widget> &widget, bool expand)
{
	mInfosByWidget.at(widget).Expand = expand;
	UpdateCompartment(widget, BaseContainer::GetCompartment(widget));
	UpdateLayout();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::SetWidgetAlignment(const shared_ptr<Widget> &widget, const ContentAlignment &alignment)
{
	mInfosByWidget.at(widget).Alignment = alignment;
	UpdateLayout();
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
	UpdateLayout();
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
void LinearContainer<BaseContainer>::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	if (oldSize != newSize)
		UpdateLayout();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::HandleFlowChanged(const ContentFlow &oldFlow, const ContentFlow &newFlow)
{
	UpdateLayout();
}

template <typename BaseContainer>
bool LinearContainer<BaseContainer>::GetWidgetProgrammerMovable(const shared_ptr<Widget> &widget) const
{
	return false;
}

template <typename BaseContainer>
vec<bool, 3> LinearContainer<BaseContainer>::GetWidgetProgrammerResizableDimensions(const shared_ptr<Widget> &widget) const
{
	return { false, false, false };
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::HandleCompartmentMoved(const shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose)
{
	if (BaseContainer::GetCompartment(widget)->GetGrabbed())
		UpdatePlacement();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::HandleCompartmentResized(const shared_ptr<Widget> &widget, const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	UpdateLayout();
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
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::HandleCompartmentReleased(const shared_ptr<Widget> &widget)
{
	auto dir = GetDirection().GetPhysicalVector(BaseContainer::GetFlow());
	multimap<double, shared_ptr<Widget>> widgetsByL;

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

	UpdatePlacement();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::UpdateLayout()
{
	// Recursion Guard
	if (mAlteringLayout)
		return;
	mAlteringLayout = true;

	auto expandingWidgetCount = mWidgetsIndexed.size();
	auto freeSize = BaseContainer::GetSize();
	auto dirD = GetDirection().GetPhysicalDirection(BaseContainer::GetFlow());

	// Calcuate size of widget if all widgets shared the free space equally.
	double widgetWidth = (dirD.Axis != ContentAxis::X) ? X(freeSize) : X(freeSize)/expandingWidgetCount;
	double widgetHeight = (dirD.Axis != ContentAxis::Y) ? Y(freeSize) : Y(freeSize)/expandingWidgetCount;
	double widgetDepth = (dirD.Axis != ContentAxis::Z) ? Z(freeSize) : Z(freeSize)/expandingWidgetCount;

	for (auto &&widgetInfoPair : mInfosByWidget)
	{
		auto &&widget = widgetInfoPair.first;
		bool expand = widgetInfoPair.second.Expand;

		// TODO: UpdateWidgetRules? Probably not here.

		/*
			If widget is expanding and it's Maximum Size is less than the allocated size,
			go ahead and set it's size and temporarily mark it as not expanding.
		*/
		if (expand)
		{
			switch (dirD.Axis)
			{
				case ContentAxis::X:
					if (X(BaseContainer::GetMaximumArrangementSize(widget)) <= widgetWidth)
					{
						BaseContainer::SetArrangementSize(widget, widgetWidth, nullopt, nullopt);
						expand = false;
					}
					break;
				case ContentAxis::Y:
					if (Y(BaseContainer::GetMaximumArrangementSize(widget)) <= widgetHeight)
					{
						BaseContainer::SetArrangementSize(widget, nullopt, widgetHeight, nullopt);
						expand = false;
					}
					break;
				case ContentAxis::Z:
					if (Z(BaseContainer::GetMaximumArrangementSize(widget)) <= widgetDepth)
					{
						BaseContainer::SetArrangementSize(widget, nullopt, nullopt, widgetDepth);
						expand = false;
					}
					break;
				case ContentAxis::LogicalPrimary:
				case ContentAxis::LogicalSecondary:
				case ContentAxis::LogicalTertiary:
					// TODO: Assert Fail
					break;
			}
		}

		const auto widgetArrangementSize = BaseContainer::GetArrangementSize(widgetInfoPair.first);

		// Track number of expanding widgets and free space available for expanding widgets.
		if (!expand)
		{
			--expandingWidgetCount;

			switch (dirD.Axis)
			{
				case ContentAxis::X:
					X(freeSize) -= X(widgetArrangementSize);
					break;
				case ContentAxis::Y:
					Y(freeSize) -= Y(widgetArrangementSize);
					break;
				case ContentAxis::Z:
					Z(freeSize) -= Z(widgetArrangementSize);
					break;
				case ContentAxis::LogicalPrimary:
				case ContentAxis::LogicalSecondary:
				case ContentAxis::LogicalTertiary:
					// TODO: Assert Fail
					break;
			}
		}
	}

	// TODO: What happens if non-expanding Widget alone are too big?

	widgetWidth = (dirD.Axis != ContentAxis::X) ? X(freeSize) : X(freeSize)/expandingWidgetCount;
	widgetHeight = (dirD.Axis != ContentAxis::Y) ? Y(freeSize) : Y(freeSize)/expandingWidgetCount;
	widgetDepth = (dirD.Axis != ContentAxis::Z) ? Z(freeSize) : Z(freeSize)/expandingWidgetCount;

	vec<double, 3> minimumSize = {0.0, 0.0, 0.0};
	vec<double, 3> preferredSize = {0.0, 0.0, 0.0};

	for (auto &&widgetInfoPair : mInfosByWidget)
	{
		const auto &widget = widgetInfoPair.first;

		if (!BaseContainer::GetCompartment(widget)->GetGrabbed())
		{
			if (widgetInfoPair.second.Expand)
				BaseContainer::SetArrangementSize(widget, {widgetWidth, widgetHeight, widgetDepth});
			else
			{
				switch (dirD.Axis)
				{
					case ContentAxis::X:
						BaseContainer::SetArrangementSize(widget, nullopt, widgetHeight, widgetDepth);
						break;
					case ContentAxis::Y:
						BaseContainer::SetArrangementSize(widget, widgetWidth, nullopt, widgetDepth);
						break;
					case ContentAxis::Z:
						BaseContainer::SetArrangementSize(widget, widgetWidth, widgetHeight, nullopt);
						break;
					case ContentAxis::LogicalPrimary:
					case ContentAxis::LogicalSecondary:
					case ContentAxis::LogicalTertiary:
						// TODO: Assert Fail
						break;
				}
			}
		}

		auto widgetMinimumArrangementSize = BaseContainer::GetMinimumArrangementSize(widget);

		auto widgetPreferredArrangementSize =
			widget->GetIsAutoSized() ?
				BaseContainer::GetPreferredArrangementSize(widget) :
				BaseContainer::GetArrangementSize(widget);

		// Accumlate container's size specs.
		switch (dirD.Axis)
		{
			case ContentAxis::X:
				X(minimumSize) += X(widgetMinimumArrangementSize);
				Y(minimumSize) = max(Y(minimumSize), Y(widgetMinimumArrangementSize));
				Z(minimumSize) = max(Z(minimumSize), Z(widgetMinimumArrangementSize));
				X(preferredSize) += X(widgetPreferredArrangementSize);
				Y(preferredSize) = max(Y(preferredSize), Y(widgetPreferredArrangementSize));
				Z(preferredSize) = max(Z(preferredSize), Z(widgetPreferredArrangementSize));
				break;
			case ContentAxis::Y:
				X(minimumSize) = max(X(minimumSize), X(widgetMinimumArrangementSize));
				Y(minimumSize) += Y(widgetMinimumArrangementSize);
				Z(minimumSize) = max(Z(minimumSize), Z(widgetMinimumArrangementSize));
				X(preferredSize) = max(X(preferredSize), X(widgetPreferredArrangementSize));
				Y(preferredSize) += Y(widgetPreferredArrangementSize);
				Z(preferredSize) = max(Z(preferredSize), Z(widgetPreferredArrangementSize));
				break;
			case ContentAxis::Z:
				X(minimumSize) = max(X(minimumSize), X(widgetMinimumArrangementSize));
				Y(minimumSize) = max(Y(minimumSize), Y(widgetMinimumArrangementSize));
				Z(minimumSize) += Z(widgetMinimumArrangementSize);
				X(preferredSize) = max(X(preferredSize), X(widgetPreferredArrangementSize));
				Y(preferredSize) = max(Y(preferredSize), Y(widgetPreferredArrangementSize));
				Z(preferredSize) += Z(widgetPreferredArrangementSize);
				break;
			case ContentAxis::LogicalPrimary:
			case ContentAxis::LogicalSecondary:
			case ContentAxis::LogicalTertiary:
				// TODO: Assert Fail
				break;
		}
	}

	// Update size specs.
	BaseContainer::SetMinimumSize(minimumSize);
	BaseContainer::SetPreferredSize(preferredSize);

	mAlteringLayout = false;

	UpdatePlacement();
}

static inline double OneWayClamp(double val, double clamp, double dir)
{
	if (dir == 0)
		return clamp;
	else if (dir < 0)
		return max(val, clamp);
	else
		return min(val, clamp);
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::UpdatePlacement()
{
	const auto dir = GetDirection().GetPhysicalVector(BaseContainer::GetFlow());
	multimap<double, shared_ptr<Widget>> widgetsByL;
	bool isAnyWidgetGrabbed = false;

	// Generate ordered list of widgets based on Direction position, accumulate occupied along space, and check if any widget is grabbed.
	double occupiedLength = 0;
	for (auto &&widget : mWidgetsIndexed)
	{
		widgetsByL.insert(make_pair(cwise_product_sum(dir, widget->GetPosition()), widget));
		occupiedLength += abs(cwise_product_sum(dir, BaseContainer::GetArrangementSize(widget)));

		// Update isAnyWidgetGrabbed.
		if (!isAnyWidgetGrabbed && BaseContainer::GetCompartment(widget)->GetGrabbed())
			isAnyWidgetGrabbed = true;
	}

	const auto &containerSizeHalf = BaseContainer::GetSize()/2;
	vec<double, 3> xyz = char(mGravity) * cwise_product(dir, containerSizeHalf) - (occupiedLength * (char(mGravity) + 1)/2) * dir;

	if (isAnyWidgetGrabbed)
	{
		shared_ptr<Widget> widgetPrevious = nullptr;

		for (auto itr = widgetsByL.begin(); itr != widgetsByL.end(); /* incremented during loop */)
		{
			auto &&widget = itr->second;
			shared_ptr<Widget> widgetNext = nullptr;

			if (++itr != widgetsByL.end())
				widgetNext = itr->second;

			const auto widgetArSizeHalf = BaseContainer::GetArrangementSize(widget)/2;
			xyz += cwise_product(dir, widgetArSizeHalf);

			double ox = 0;
			double oy = 0;
			double oz = 0;

			// Calculate position offset if previous widget is grabbed.
			if (widgetPrevious && BaseContainer::GetCompartment(widgetPrevious)->GetGrabbed())
			{
				const auto &wpPos = widgetPrevious->GetPosition();
				const auto &wpArSizeHalf = BaseContainer::GetArrangementSize(widgetPrevious)/2;
				auto delta = cwise_product(dir, widgetArSizeHalf + wpArSizeHalf);

				ox += (X(wpArSizeHalf)/X(widgetArSizeHalf)) * OneWayClamp((X(xyz) - X(delta)) - X(wpPos), 0, X(dir));
				oy += (Y(wpArSizeHalf)/Y(widgetArSizeHalf)) * OneWayClamp((Y(xyz) - Y(delta)) - Y(wpPos), 0, Y(dir));
				oz += (Z(wpArSizeHalf)/Z(widgetArSizeHalf)) * OneWayClamp((Z(xyz) - Z(delta)) - Z(wpPos), 0, Z(dir));
			}

			// Calculate position offset if next widget is grabbed.
			if (widgetNext && BaseContainer::GetCompartment(widgetNext)->GetGrabbed())
			{
				const auto &wnPos = widgetNext->GetPosition();
				const auto &wnArSizeHalf = BaseContainer::GetArrangementSize(widgetNext)/2;
				auto delta = cwise_product(dir, widgetArSizeHalf + BaseContainer::GetArrangementSize(widgetNext)/2);

				ox += (X(wnArSizeHalf)/X(widgetArSizeHalf)) * OneWayClamp((X(xyz) + X(delta)) - X(wnPos), 0, -X(dir));
				oy += (Y(wnArSizeHalf)/Y(widgetArSizeHalf)) * OneWayClamp((Y(xyz) + Y(delta)) - Y(wnPos), 0, -Y(dir));
				oz += (Z(wnArSizeHalf)/Z(widgetArSizeHalf)) * OneWayClamp((Z(xyz) + Z(delta)) - Z(wnPos), 0, -Z(dir));
			}

			// Apply position offset if current widget is NOT grabbed.
			if (!BaseContainer::GetCompartment(widget)->GetGrabbed())
			{
				Box box = Box(Pose(X(xyz) + ox, Y(xyz) + oy, Z(xyz) + oz), BaseContainer::GetArrangementSize(widget));
				BaseContainer::Constrict(box);

				widget->SetPose(box.Pose);
			}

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

			vec<double, 3> alignment = mInfosByWidget.at(widget).Alignment.GetXYZ(BaseContainer::GetFlow());
			alignment = cwise_product(alignment, vec<double, 3>{1 - abs(X(dir)), 1 - abs(Y(dir)), 1 - abs(Z(dir))});
			alignment = cwise_product(alignment, containerSizeHalf - widgetArSizeHalf);

			Box box = Box(Pose(xyz + alignment), BaseContainer::GetArrangementSize(widget));
			BaseContainer::Constrict(box);
			widget->SetPose(box.Pose);

			xyz += cwise_product(dir, widgetArSizeHalf);
		}
	}
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::UpdateWidgetRules(const shared_ptr<Widget> &widget)
{
	const auto &widgetInfo = mWidgetInfos.at(widget);

	SetWidgetProgrammerMovable(widget, false);
	SetWidgetUserMovable(widget, true);

	vec<bool, 3> resizableDimensions { false, false, false };
	const auto alongMask = GetDirection().GetPositivePhysicalVectorMask(GetFlow());
	const auto acrossMask = cwize_not(alongFactor);

	switch (widgetInfo.AcrossSizeMode)
	{
		case AcrossSizeMode::Preferred:
		case AcrossSizeMode::Max:
			break;
		case AcrossSizeMode::Manual:
			resizableDimensions = cwize_or(resizableDimensions, acrossMask);
			break;
	}

	switch (widgetInfo.AlongSizeMode)
	{
		case AlongSizeMode::Preferred:
		case AlongSizeMode::Max:
			break;
		case AlongSizeMode::MaximizedManual:
		case AlongSizeMode::Manual:
			resizableDimensions = cwize_or(resizableDimensions, alongMask);
			break;
	}

	SetWidgetProgrammerMovable(widget, resizableDimensions);
	SetWidgetUserMovable(widget, resizableDimensions);
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::UpdateWidgetSize(const shared_ptr<Widget> &widget)
{
	const auto &widgetInfo = mWidgetInfos.at(widget);

	vec<double, 3> widgetSize { 0, 0, 0 };
	const auto alongFactor = GetDirection().GetPositivePhysicalVector(GetFlow());
	const auto acrossFactor = vec<double, 3>{1, 1, 1} - alongFactor;

	switch (widgetInfo.AcrossSizeMode)
	{
		case AcrossSizeMode::Preferred:
			widgetSize = cwise_product(acrossFactor, BaseContainer::GetPreferredArrangementSize(widget));
			break;
		case AcrossSizeMode::Max:
			// TODO: Handle in Update Arrangement?
			break;
		case AcrossSizeMode::Manual:
			widgetSize = cwise_product(acrossFactor, BaseContainer::GetArrangementSize(widget));
			break;
	}

	switch (widgetInfo.AlongSizeMode)
	{
		case AlongSizeMode::Preferred:
			widgetSize = cwise_product(alongFactor, BaseContainer::GetPreferredArrangementSize(widget));
			break;
		case AlongSizeMode::Max:
			// TODO: Handle in Update Arrangement?
			[[fallthrough]];
		case AlongSizeMode::MaximizedManual:
			// TODO: Handle in Update Arrangement?
			[[fallthrough]];
		case AlongSizeMode::Manual:
			widgetSize = cwise_product(alongFactor, BaseContainer::GetArrangementSize(widget));
			break;
	}

	BaseContainer::SetArrangementSize(widget, widgetSize);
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
	template class LinearContainer<Panel>;
	template class LinearContainer<Space>;
}
}
}
}
}
