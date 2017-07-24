#include "LinearSpace.hpp"

#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Fencing/CubeFence.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Fencing;

LinearSpace::LinearSpace(const utf8 &name, ContentDirection direction) :
	Container2(name),
	mDirection(direction)
{
}

LinearSpace::LinearSpace(ContentDirection direction) :
	LinearSpace("Linear Space", direction)
{
}

void LinearSpace::AddWidget(const shared_ptr<Widget> &widget)
{
	AddWidget(widget, mWidgetsIndexed.size());
}

void LinearSpace::AddWidget(const shared_ptr<Widget> &widget, size_t index)
{
	AddWidgetInternal(widget);

	mIndexesByWidget.emplace
	(
		piecewise_construct,
		forward_as_tuple(widget),
		forward_as_tuple(index)
	);

	auto fixStart = mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index, widget) + 1;

	for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
		++mIndexesByWidget.at(*fixItr);
}

void LinearSpace::RemoveWidget(const shared_ptr<Widget> &widget)
{
	if (mIndexesByWidget.count(widget))
	{
		size_t index = mIndexesByWidget.at(widget);
		auto fixStart = mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index);

		for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
			--mIndexesByWidget.at(*fixItr);

		mIndexesByWidget.erase(widget);
		RemoveWidgetInternal(widget);
	}
}

void LinearSpace::RemoveWidget(size_t index)
{
	RemoveWidget(mWidgetsIndexed[index]);
}

inline shared_ptr<Widget> LinearSpace::GetWidgetByIndex(size_t index) const
{
	return mWidgetsIndexed[index];
}

inline size_t LinearSpace::GetIndexOfWidget(const shared_ptr<Widget> &widget) const
{
	return mIndexesByWidget.at(widget);
}

void LinearSpace::SetIndexOfWidget(const shared_ptr<Widget> &widget, size_t index)
{
	size_t index0 = mIndexesByWidget.at(widget);
	size_t index1 = index;

	mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index0);
	mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index1, widget);

	for (size_t i = min(index0, index1); i <= max(index0, index1); ++i)
		mIndexesByWidget.at(mWidgetsIndexed[i]) = i;
}

ContentDirection LinearSpace::GetDirection() const
{
	return mDirection;
}

void LinearSpace::SetDirection(ContentDirection direction)
{
	mDirection = direction;
	UpdateLayout();
}

void LinearSpace::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	UpdateLayout();
}

shared_ptr<Compartment> LinearSpace::CreateCompartment(const shared_ptr<Widget> &widget) const
{
	auto compartment = yield_shared(new Compartment(widget, yield_shared(new CubeFence())));

	compartment->SetAllowUserResizing(false);
	return compartment;
}

void LinearSpace::UpdateCompartment(const shared_ptr<Widget> &widget, const shared_ptr<Compartment> &compartment)
{
	if (GetAllowUserArrangement())
	{
		compartment->SetFenceVisible(true);
		compartment->SetAllowUserMovement(true);
	}
	else
	{
		compartment->SetFenceVisible(false);
		compartment->SetAllowUserMovement(false);
	}
}

void LinearSpace::HandleCompartmentMoved(const shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose)
{
	if (GetCompartment(widget)->GetGrabbed())
		UpdatePlacement();
}

static inline vec<double, 3> cwise_product(const vec<double, 3> &a, const vec<double, 3> &b)
{
	return { X(a) * X(b), Y(a) * Y(b), Z(a) * Z(b) };
}

static inline double cwise_product_sum(const vec<double, 3> &a, const vec<double, 3> &b)
{
	return + X(a) * X(b) + Y(a) * Y(b) + Z(a) * Z(b);
}

void LinearSpace::HandleCompartmentReleased(const shared_ptr<Widget> &widget)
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

void LinearSpace::UpdateLayout()
{
	auto containerSize = GetSize();
	auto dir = GetDirection().GetPhysicalDirection(GetFlow());

	double widgetWidth = X(dir) == 0 ? X(containerSize) : X(containerSize)/mWidgetsIndexed.size();
	double widgetHeight = Y(dir) == 0 ? Y(containerSize) : Y(containerSize)/mWidgetsIndexed.size();
	double widgetDepth = Z(dir) == 0 ? Z(containerSize) : Z(containerSize)/mWidgetsIndexed.size();

	for (auto &&widget : mWidgetsIndexed)
		SetArrangementSize(widget, {widgetWidth, widgetHeight, widgetDepth});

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

void LinearSpace::UpdatePlacement()
{
	auto dir = GetDirection().GetPhysicalDirection(GetFlow());
	multimap<double, shared_ptr<Widget>> widgetsByL;
	bool isAnyWidgetGrabbed = false;

	for (auto &&widget : mWidgetsIndexed)
	{
		widgetsByL.insert(make_pair(cwise_product_sum(dir, widget->GetPosition()), widget));

		if (!isAnyWidgetGrabbed && GetCompartment(widget)->GetGrabbed())
			isAnyWidgetGrabbed = true;
	}

	vec<double, 3> xyz = cwise_product(dir, -GetSize()/2);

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
				auto delta = cwise_product(dir, widgetArSizeHalf + GetArrangementSize(widgetPrevious)/2);

				ox += OneWayClamp((X(xyz) - X(delta)) - X(wpPos), 0, X(dir));
				oy += OneWayClamp((Y(xyz) - Y(delta)) - Y(wpPos), 0, Y(dir));
				oz += OneWayClamp((Z(xyz) - Z(delta)) - Z(wpPos), 0, Z(dir));
			}

			if (widgetNext && GetCompartment(widgetNext)->GetGrabbed())
			{
				const auto &wnPos = widgetNext->GetPosition();
				auto delta = cwise_product(dir, widgetArSizeHalf + GetArrangementSize(widgetNext)/2);

				ox += OneWayClamp((X(xyz) + X(delta)) - X(wnPos), 0, -X(dir));
				oy += OneWayClamp((Y(xyz) + Y(delta)) - Y(wnPos), 0, -Y(dir));
				oz += OneWayClamp((Z(xyz) + Z(delta)) - Z(wnPos), 0, -Z(dir));
			}

			if (!GetCompartment(widget)->GetGrabbed())
				widget->SetPose(X(xyz) + ox, Y(xyz) + oy, Z(xyz) + oz);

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
			widget->SetPose(Pose(xyz));
			xyz += cwise_product(dir, widgetArSizeHalf);
		}
	}
}
