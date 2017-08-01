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
LinearContainer<BaseContainer>::WidgetInfo::WidgetInfo(size_t index, const ContentAlignment &alignment, bool expand) :
	Index(index),
	Alignment(alignment),
	Expand(expand)
{
}

template <typename BaseContainer>
LinearContainer<BaseContainer>::LinearContainer(const utf8 &name, ContentDirection direction) :
	BaseContainer(name),
	mDirection(direction),
	mGravity(ContentLinearPosition::Start)
{
}

template <typename BaseContainer>
LinearContainer<BaseContainer>::~LinearContainer()
{
}

template <typename BaseContainer>
bool LinearContainer<BaseContainer>::GetIsAutoSizedArea() const
{
	return mIsAutoSizedArea;
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::SetIsAutoSizedArea(bool isAutoSizedArea)
{
	mIsAutoSizedArea = isAutoSizedArea;
	UpdateAutoSizing();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::AddWidget(const std::shared_ptr<Widget> &widget, bool expand)
{
	AddWidget(widget, mWidgetsIndexed.size(), ContentAlignment::Center, expand);
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::AddWidget(const std::shared_ptr<Widget> &widget, const ContentAlignment &alignment, bool expand)
{
	AddWidget(widget, mWidgetsIndexed.size(), alignment, expand);
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::AddWidget(const shared_ptr<Widget> &widget, size_t index, const ContentAlignment &alignment, bool expand)
{
	if (mWidgetsIndexed.size() < index)
		throw out_of_range("Index must be within [0, size].");

	mInfosByWidget.emplace
	(
		piecewise_construct,
		forward_as_tuple(widget),
		forward_as_tuple(index, alignment, expand)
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
	UpdateAutoSizing();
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
	UpdateAutoSizing();
	UpdateLayout();
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::UpdateCompartment(const shared_ptr<Widget> &widget, const shared_ptr<Compartment> &compartment)
{
	if (BaseContainer::GetAllowUserArrangement())
	{
		compartment->SetFenceVisible(true);
		compartment->SetAllowUserMovement(true);
		compartment->SetAllowUserResizing(!mInfosByWidget.at(widget).Expand);
	}
	else
	{
		compartment->SetFenceVisible(false);
		compartment->SetAllowUserMovement(false);
		compartment->SetAllowUserResizing(false);
	}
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
	if (oldSize != newSize)
		UpdateLayout();
}

static inline vec<double, 3> cwise_product(const vec<double, 3> &a, const vec<double, 3> &b)
{
	return { X(a) * X(b), Y(a) * Y(b), Z(a) * Z(b) };
}

static inline double cwise_product_sum(const vec<double, 3> &a, const vec<double, 3> &b)
{
	return X(a) * X(b) + Y(a) * Y(b) + Z(a) * Z(b);
}

template <typename BaseContainer>
void LinearContainer<BaseContainer>::HandleCompartmentReleased(const shared_ptr<Widget> &widget)
{
	auto dir = GetDirection().GetPhysicalVector(BaseContainer::GetFlow());
	multimap<double, shared_ptr<Widget>> widgetsByL;

	for (auto &&widget : mWidgetsIndexed)
		widgetsByL.insert(make_pair(cwise_product_sum(dir, widget->GetPosition()), widget));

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
	auto expandingWidgetCount = mWidgetsIndexed.size();
	auto freeSize = BaseContainer::GetSize();
	auto dirD = GetDirection().GetPhysicalDirection(BaseContainer::GetFlow());

	// TODO: Quit using X(dirV) == 0.
	auto dirV = GetDirection().GetPhysicalVector(BaseContainer::GetFlow());

	for (auto &&widgetInfoPair : mInfosByWidget)
	{
		bool expand = widgetInfoPair.second.Expand;

		expand = expand && ((X(dirV) == 0) || !X(widgetInfoPair.first->GetAutoSizing()));
		expand = expand && ((Y(dirV) == 0) || !Y(widgetInfoPair.first->GetAutoSizing()));
		expand = expand && ((Z(dirV) == 0) || !Z(widgetInfoPair.first->GetAutoSizing()));

		if (!expand)
		{
			--expandingWidgetCount;

			switch (dirD.Axis)
			{
				case ContentAxis::X:
					X(freeSize) -= X(BaseContainer::GetArrangementSize(widgetInfoPair.first));
					break;
				case ContentAxis::Y:
					Y(freeSize) -= Y(BaseContainer::GetArrangementSize(widgetInfoPair.first));
					break;
				case ContentAxis::Z:
					Z(freeSize) -= Z(BaseContainer::GetArrangementSize(widgetInfoPair.first));
					break;
				case ContentAxis::LogicalPrimary:
				case ContentAxis::LogicalSecondary:
				case ContentAxis::LogicalTertiary:
					// TODO: Assert Fail
					break;
			}
		}
	}

	double widgetWidth = X(dirV) == 0 ? X(freeSize) : X(freeSize)/expandingWidgetCount;
	double widgetHeight = Y(dirV) == 0 ? Y(freeSize) : Y(freeSize)/expandingWidgetCount;
	double widgetDepth = Z(dirV) == 0 ? Z(freeSize) : Z(freeSize)/expandingWidgetCount;

	vec<double, 3> preferredSize = {0.0, 0.0, 0.0};

	for (auto &&widgetInfoPair : mInfosByWidget)
	{
		const auto &widget = widgetInfoPair.first;

		if (widgetInfoPair.second.Expand && !BaseContainer::GetCompartment(widget)->GetGrabbed())
			BaseContainer::SetArrangementSize(widget, {widgetWidth, widgetHeight, widgetDepth});

		auto widgetPreferredArrangementSize = BaseContainer::GetPreferredArrangementSize(widget);

		X(preferredSize) =
			(X(dirV) == 0) ?
				max(X(preferredSize), X(widgetPreferredArrangementSize)) :
				(X(preferredSize) + X(widgetPreferredArrangementSize));
		Y(preferredSize) =
			(Y(dirV) == 0) ?
				max(Y(preferredSize), Y(widgetPreferredArrangementSize)) :
				(Y(preferredSize) + Y(widgetPreferredArrangementSize));
		Z(preferredSize) =
			(Z(dirV) == 0) ?
				max(Z(preferredSize), Z(widgetPreferredArrangementSize)) :
				(Z(preferredSize) + Z(widgetPreferredArrangementSize));
	}

	BaseContainer::SetPreferredSize(preferredSize);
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

	double occupiedLength = 0;

	for (auto &&widget : mWidgetsIndexed)
	{
		widgetsByL.insert(make_pair(cwise_product_sum(dir, widget->GetPosition()), widget));
		occupiedLength += abs(cwise_product_sum(dir, BaseContainer::GetArrangementSize(widget)));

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

			if (widgetPrevious && BaseContainer::GetCompartment(widgetPrevious)->GetGrabbed())
			{
				const auto &wpPos = widgetPrevious->GetPosition();
				const auto &wpArSizeHalf = BaseContainer::GetArrangementSize(widgetPrevious)/2;
				auto delta = cwise_product(dir, widgetArSizeHalf + wpArSizeHalf);

				ox += (X(wpArSizeHalf)/X(widgetArSizeHalf)) * OneWayClamp((X(xyz) - X(delta)) - X(wpPos), 0, X(dir));
				oy += (Y(wpArSizeHalf)/Y(widgetArSizeHalf)) * OneWayClamp((Y(xyz) - Y(delta)) - Y(wpPos), 0, Y(dir));
				oz += (Z(wpArSizeHalf)/Z(widgetArSizeHalf)) * OneWayClamp((Z(xyz) - Z(delta)) - Z(wpPos), 0, Z(dir));
			}

			if (widgetNext && BaseContainer::GetCompartment(widgetNext)->GetGrabbed())
			{
				const auto &wnPos = widgetNext->GetPosition();
				const auto &wnArSizeHalf = BaseContainer::GetArrangementSize(widgetNext)/2;
				auto delta = cwise_product(dir, widgetArSizeHalf + BaseContainer::GetArrangementSize(widgetNext)/2);

				ox += (X(wnArSizeHalf)/X(widgetArSizeHalf)) * OneWayClamp((X(xyz) + X(delta)) - X(wnPos), 0, -X(dir));
				oy += (Y(wnArSizeHalf)/Y(widgetArSizeHalf)) * OneWayClamp((Y(xyz) + Y(delta)) - Y(wnPos), 0, -Y(dir));
				oz += (Z(wnArSizeHalf)/Z(widgetArSizeHalf)) * OneWayClamp((Z(xyz) + Z(delta)) - Z(wnPos), 0, -Z(dir));
			}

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
void LinearContainer<BaseContainer>::UpdateAutoSizing()
{
	const auto axis = GetDirection().GetPhysicalDirection(BaseContainer::GetFlow()).Axis;

	switch (axis)
	{
		case ContentAxis::X:
			BaseContainer::SetAutoSizing(false, mIsAutoSizedArea, Z(BaseContainer::GetAutoSizing()));
			break;
		case ContentAxis::Y:
			BaseContainer::SetAutoSizing(mIsAutoSizedArea, false, Z(BaseContainer::GetAutoSizing()));
			break;
		case ContentAxis::Z:
			BaseContainer::SetAutoSizing(mIsAutoSizedArea, mIsAutoSizedArea, Z(BaseContainer::GetAutoSizing()));
			break;
		case ContentAxis::LogicalPrimary:
		case ContentAxis::LogicalSecondary:
		case ContentAxis::LogicalTertiary:
			// TODO: Assert Fail
			break;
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
	template class LinearContainer<Panel>;
	template class LinearContainer<Space>;
}
}
}
}
}
