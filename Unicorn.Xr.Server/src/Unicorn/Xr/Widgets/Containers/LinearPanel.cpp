#include "LinearPanel.hpp"

#include <stdexcept>

#include "Unicorn/Xr/Widgets/Compartment.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

LinearPanel::WidgetInfo::WidgetInfo(size_t index, bool expand) :
	Index(index),
	Expand(expand)
{
}

LinearPanel::LinearPanel(const utf8 &name, ContentDirection direction) :
	Panel2(name),
	mDirection(direction),
	mGravity(ContentLinearPosition::Start)
{
}

LinearPanel::LinearPanel(ContentDirection direction) :
	LinearPanel("Linear Panel", direction)
{
}

void LinearPanel::AddWidget(const std::shared_ptr<Widget> &widget, bool expand)
{
	AddWidget(widget, mWidgetsIndexed.size(), expand);
}

void LinearPanel::AddWidget(const shared_ptr<Widget> &widget, size_t index, bool expand)
{
	if (mWidgetsIndexed.size() < index)
		throw out_of_range("Index must be within [0, size].");

	mInfosByWidget.emplace
	(
		piecewise_construct,
		forward_as_tuple(widget),
		forward_as_tuple(index, expand)
	);

	auto fixStart = mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index, widget) + 1;

	for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
		++mInfosByWidget.at(*fixItr).Index;

	AddWidgetInternal(widget);

	UpdateLayout();
}

void LinearPanel::RemoveWidget(const shared_ptr<Widget> &widget)
{
	if (mInfosByWidget.count(widget))
	{
		size_t index = mInfosByWidget.at(widget).Index;
		auto fixStart = mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index);

		for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
			--mInfosByWidget.at(*fixItr).Index;

		mInfosByWidget.erase(widget);
		RemoveWidgetInternal(widget);
	}
}

void LinearPanel::RemoveWidget(size_t index)
{
	RemoveWidget(mWidgetsIndexed[index]);
}

inline shared_ptr<Widget> LinearPanel::GetWidgetByIndex(size_t index) const
{
	return mWidgetsIndexed[index];
}

inline size_t LinearPanel::GetIndexOfWidget(const shared_ptr<Widget> &widget) const
{
	return mInfosByWidget.at(widget).Index;
}

void LinearPanel::SetIndexOfWidget(const shared_ptr<Widget> &widget, size_t index)
{
	size_t index0 = mInfosByWidget.at(widget).Index;
	size_t index1 = index;

	mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index0);
	mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index1, widget);

	for (size_t i = min(index0, index1); i <= max(index0, index1); ++i)
		mInfosByWidget.at(mWidgetsIndexed[i]).Index = i;
}

void LinearPanel::SetWidgetExpand(const shared_ptr<Widget> &widget, bool expand)
{
	mInfosByWidget.at(widget).Expand = expand;
	UpdateCompartment(widget, GetCompartment(widget));
	UpdateLayout();
}

ContentDirection LinearPanel::GetDirection() const
{
	return mDirection;
}

void LinearPanel::SetDirection(ContentDirection direction)
{
	mDirection = direction;
	UpdateLayout();
}

Flow::ContentLinearPosition LinearPanel::GetGravity() const
{
	return mGravity;
}

void LinearPanel::SetGravity(Flow::ContentLinearPosition gravity)
{
	mGravity = gravity;
	UpdatePlacement();
}

void LinearPanel::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	UpdateLayout();
}

void LinearPanel::UpdateCompartment(const shared_ptr<Widget> &widget, const shared_ptr<Compartment> &compartment)
{
	if (GetAllowUserArrangement())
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

void LinearPanel::HandleCompartmentMoved(const shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose)
{
	if (GetCompartment(widget)->GetGrabbed())
		UpdatePlacement();
}

void LinearPanel::HandleCompartmentResized(const shared_ptr<Widget> &widget, const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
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
	return + X(a) * X(b) + Y(a) * Y(b) + Z(a) * Z(b);
}

void LinearPanel::HandleCompartmentReleased(const shared_ptr<Widget> &widget)
{
	auto dir = GetDirection().GetPhysicalDirection(GetFlow());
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

void LinearPanel::UpdateLayout()
{
	auto expandingWidgetCount = mWidgetsIndexed.size();
	auto freeSize = GetSize();
	auto dir = GetDirection().GetPhysicalDirection(GetFlow());

	for (auto &&widgetInfoPair : mInfosByWidget)
	{
		if (!widgetInfoPair.second.Expand)
		{
			--expandingWidgetCount;

			if (X(dir) != 0)
				X(freeSize) -= X(GetArrangementSize(widgetInfoPair.first));

			if (Y(dir) != 0)
				Y(freeSize) -= Y(GetArrangementSize(widgetInfoPair.first));

			if (Z(dir) != 0)
				Z(freeSize) -= Z(GetArrangementSize(widgetInfoPair.first));
		}
	}

	double widgetWidth = X(dir) == 0 ? X(freeSize) : X(freeSize)/expandingWidgetCount;
	double widgetHeight = Y(dir) == 0 ? Y(freeSize) : Y(freeSize)/expandingWidgetCount;
	double widgetDepth = Z(dir) == 0 ? Z(freeSize) : Z(freeSize)/expandingWidgetCount;

	for (auto &&widgetInfoPair : mInfosByWidget)
	{
		if (widgetInfoPair.second.Expand && !GetCompartment(widgetInfoPair.first)->GetGrabbed())
			SetArrangementSize(widgetInfoPair.first, {widgetWidth, widgetHeight, widgetDepth});
	}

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

static inline void Constrict(const LinearPanel &container, Box &box)
{
	double containerDepthHalf = Z(container.GetSize())/2;

	X(box.Pose.Orientation) = 0;
	Y(box.Pose.Orientation) = 0;

	if (mag(box.Pose.Orientation) == 0)
		box.Pose.Orientation = identity_quat<double>();
	else
		normalize(box.Pose.Orientation);

	Z(box.Pose.Position) = -containerDepthHalf + Z(box.Size)/2;
}

void LinearPanel::UpdatePlacement()
{
	auto dir = GetDirection().GetPhysicalDirection(GetFlow());
	multimap<double, shared_ptr<Widget>> widgetsByL;
	bool isAnyWidgetGrabbed = false;

	double occupiedLength = 0;

	for (auto &&widget : mWidgetsIndexed)
	{
		widgetsByL.insert(make_pair(cwise_product_sum(dir, widget->GetPosition()), widget));
		occupiedLength += abs(cwise_product_sum(dir, GetArrangementSize(widget)));

		if (!isAnyWidgetGrabbed && GetCompartment(widget)->GetGrabbed())
			isAnyWidgetGrabbed = true;
	}

	vec<double, 3> xyz = char(mGravity) * cwise_product(dir, GetSize()/2) - (occupiedLength * (char(mGravity) + 1)/2) * dir;

	if (isAnyWidgetGrabbed)
	{
		shared_ptr<Widget> widgetPrevious = nullptr;

		for (auto itr = widgetsByL.begin(); itr != widgetsByL.end(); /* incremented during loop */)
		{
			auto &&widget = itr->second;
			shared_ptr<Widget> widgetNext = nullptr;

			if (++itr != widgetsByL.end())
				widgetNext = itr->second;

			const auto widgetArSizeHalf = GetArrangementSize(widget)/2;
			xyz += cwise_product(dir, widgetArSizeHalf);

			double ox = 0;
			double oy = 0;
			double oz = 0;

			if (widgetPrevious && GetCompartment(widgetPrevious)->GetGrabbed())
			{
				const auto &wpPos = widgetPrevious->GetPosition();
				const auto &wpArSizeHalf = GetArrangementSize(widgetPrevious)/2;
				auto delta = cwise_product(dir, widgetArSizeHalf + wpArSizeHalf);

				ox += (X(wpArSizeHalf)/X(widgetArSizeHalf)) * OneWayClamp((X(xyz) - X(delta)) - X(wpPos), 0, X(dir));
				oy += (Y(wpArSizeHalf)/Y(widgetArSizeHalf)) * OneWayClamp((Y(xyz) - Y(delta)) - Y(wpPos), 0, Y(dir));
				oz += (Z(wpArSizeHalf)/Z(widgetArSizeHalf)) * OneWayClamp((Z(xyz) - Z(delta)) - Z(wpPos), 0, Z(dir));
			}

			if (widgetNext && GetCompartment(widgetNext)->GetGrabbed())
			{
				const auto &wnPos = widgetNext->GetPosition();
				const auto &wnArSizeHalf = GetArrangementSize(widgetNext)/2;
				auto delta = cwise_product(dir, widgetArSizeHalf + GetArrangementSize(widgetNext)/2);

				ox += (X(wnArSizeHalf)/X(widgetArSizeHalf)) * OneWayClamp((X(xyz) + X(delta)) - X(wnPos), 0, -X(dir));
				oy += (Y(wnArSizeHalf)/Y(widgetArSizeHalf)) * OneWayClamp((Y(xyz) + Y(delta)) - Y(wnPos), 0, -Y(dir));
				oz += (Z(wnArSizeHalf)/Z(widgetArSizeHalf)) * OneWayClamp((Z(xyz) + Z(delta)) - Z(wnPos), 0, -Z(dir));
			}

			if (!GetCompartment(widget)->GetGrabbed())
			{
				Box box = Box(Pose(X(xyz) + ox, Y(xyz) + oy, Z(xyz) + oz), GetArrangementSize(widget));
				Constrict(*this, box);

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
			const auto widgetArSizeHalf = GetArrangementSize(widget)/2;

			xyz += cwise_product(dir, widgetArSizeHalf);

			Box box = Box(Pose(xyz), GetArrangementSize(widget));
			Constrict(*this, box);
			widget->SetPose(box.Pose);

			xyz += cwise_product(dir, widgetArSizeHalf);
		}
	}
}
