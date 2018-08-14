#define BOOST_BIND_NO_PLACEHOLDERS

#include "Container.hpp"
#include "Unicorn/Xr/Widgets/Compartment.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::adaptors;
using namespace boost::qvm;
using namespace boost::signals2;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

Container::WidgetInfo::WidgetInfo
(
	const shared_ptr<class Compartment> &compartment,
	scoped_connection compartmentPoseChangedConnection,
	scoped_connection compartmentSizeChangedConnection,
	scoped_connection compartmentGrabbedChangedConnection,
	scoped_connection compartmentSizeSpecsChangedConnection,
	scoped_connection isAutoSizedChangedConnection
) :
	Compartment(compartment),
	ProgrammerMovable(false),
	ProgrammerResizableDimensions({false, false, false}),
	UserMovable(false),
	UserResizableDimensions({false, false, false}),
	CompartmentPoseChangedConnection(move(compartmentPoseChangedConnection)),
	CompartmentSizeChangedConnection(move(compartmentSizeChangedConnection)),
	CompartmentGrabbedChangedConnection(move(compartmentGrabbedChangedConnection)),
	CompartmentSizeSpecsChangedConnection(move(compartmentSizeSpecsChangedConnection)),
	IsAutoSizedChangedConnection(move(isAutoSizedChangedConnection))
{
}

Container::Container(const utf8 &name) :
	Widget(name),
	mAllowUserArrangement(false)
{
}

auto Container::GetWidgets() -> decltype(mWidgetInfos | map_keys)
{
	return mWidgetInfos | map_keys;
}

bool Container::ContainsWidget(const shared_ptr<Widget> &widget)
{
	return (mWidgetInfos.count(widget) > 0);
}

bool Container::GetAllowUserArrangement() const
{
	return mAllowUserArrangement;
}

void Container::SetAllowUserArrangement(bool allowUserArrangement)
{
	mAllowUserArrangement = allowUserArrangement;

	for (auto &&pair : mWidgetInfos)
		UpdateCompartment(pair.first, pair.second.Compartment);
}

shared_ptr<Compartment> Container::GetCompartment(const shared_ptr<Widget> &widget)
{
	return mWidgetInfos.at(widget).Compartment;
}

Box Container::GetArrangementBox(const std::shared_ptr<Widget> &widget) const
{
	const auto &compartment = mWidgetInfos.at(widget).Compartment;

	return Box(widget->GetPose(), compartment->GetSize());
}

vec<Length, 3> Container::GetArrangementSize(const std::shared_ptr<Widget> &widget) const
{
	const auto &compartment = mWidgetInfos.at(widget).Compartment;

	return widget->GetSize() + compartment->GetPaddingSizeDelta();
}

vec<Length, 3> Container::GetMinimumArrangementSize(const shared_ptr<Widget> &widget) const
{
	const auto &compartment = mWidgetInfos.at(widget).Compartment;

	return widget->GetMinimumSize() + compartment->GetPaddingSizeDelta();
}

vec<Length, 3> Container::GetPreferredArrangementSize(const shared_ptr<Widget> &widget) const
{
	const auto &compartment = mWidgetInfos.at(widget).Compartment;

	return widget->GetPreferredSize() + compartment->GetPaddingSizeDelta();
}

vec<Length, 3> Container::GetMaximumArrangementSize(const shared_ptr<Widget> &widget) const
{
	const auto &compartment = mWidgetInfos.at(widget).Compartment;

	return widget->GetMaximumSize() + compartment->GetPaddingSizeDelta();
}

void Container::SetArrangementBox(const shared_ptr<Widget> &widget, const Box &box)
{
	widget->SetPose(box.Pose);
	SetArrangementSize(widget, box.Size);
}

void Container::SetArrangementBox(const shared_ptr<Widget> &widget, const vec<Length, 3> &position, const vec<Length, 3> &size)
{
	widget->SetPose(position);
	SetArrangementSize(widget, size);
}

void Container::SetArrangementPose(const shared_ptr<Widget> &widget, const Pose &pose)
{
	widget->SetPoseInternal(pose);
}

void Container::SetArrangementSize(const shared_ptr<Widget> &widget, const vec<Length, 3> &size)
{
	widget->SetSizeInternal(size - GetCompartment(widget)->GetPaddingSizeDelta());
}

void Container::SetArrangementSize(const shared_ptr<Widget> &widget, optional<Length> width, optional<Length> height, optional<Length> depth)
{
	auto padding = GetCompartment(widget)->GetPaddingSizeDelta();
	auto oldSize = widget->GetSize();

	auto widthVal = width ? *width - X(padding) : X(oldSize);
	auto heightVal = height ? *height - Y(padding) : Y(oldSize);
	auto depthVal = depth ? *depth - Z(padding) : Z(oldSize);

	widget->SetSizeInternal({widthVal, heightVal, depthVal});
}

void Container::AddWidgetInternal(const shared_ptr<Widget> &widget)
{
	if (!mWidgetInfos.count(widget))
	{
		auto compartment = CreateCompartment(widget);

		mWidgetInfos.emplace
		(
			piecewise_construct,
			forward_as_tuple(widget),
			forward_as_tuple
			(
				compartment,
				compartment->AddPoseChangedHandler(bind(&Container::OnCompartmentMoved, this, widget, _1, _2)),
				compartment->AddSizeChangedHandler(bind(&Container::OnCompartmentResized, this, widget, _1, _2)),
				compartment->AddGrabbedChangedHandler(bind(&Container::OnCompartmentGrabbedChanged, this, widget, _1)),
				compartment->AddSizeSpecsChangedHandler(bind(&Container::OnCompartmentSizeSpecsChanged, this, widget, _1, _2)),
				compartment->AddInnerIsAutoSizedChangedHandler(bind(&Container::OnCompartmentIsAutoSizedChanged, this, widget, _1, _2))
			)
		);

		AddChild(compartment);
		AddChild(widget);
		UpdateCompartment(widget, compartment);
		mWidgetAdded(widget);
	}
}

void Container::RemoveWidgetInternal(const shared_ptr<Widget> &widget)
{
	if (mWidgetInfos.count(widget))
	{
		auto compartment = mWidgetInfos.at(widget).Compartment;

		mWidgetInfos.erase(widget);
		RemoveChild(widget);
		RemoveChild(compartment);

		mWidgetRemoved(widget);
	}
}

bool Container::GetWidgetProgrammerMovable(const shared_ptr<Widget> &widget) const
{
	return mWidgetInfos.at(widget).ProgrammerMovable;
}

void Container::SetWidgetProgrammerMovable(const shared_ptr<Widget> &widget, bool programmerMovable)
{
	mWidgetInfos.at(widget).ProgrammerMovable = programmerMovable;
}

vec<bool, 3> Container::GetWidgetProgrammerResizableDimensions(const shared_ptr<Widget> &widget) const
{
	return mWidgetInfos.at(widget).ProgrammerResizableDimensions;
}

void Container::SetWidgetProgrammerResizableDimensions(const shared_ptr<Widget> &widget, const vec<bool, 3> &programmerResiszableDimensions)
{
	mWidgetInfos.at(widget).ProgrammerResizableDimensions = programmerResiszableDimensions;
}

bool Container::GetWidgetUserMovable(const shared_ptr<Widget> &widget) const
{
	return mWidgetInfos.at(widget).UserMovable;
}

void Container::SetWidgetUserMovable(const shared_ptr<Widget> &widget, bool userMovable)
{
	auto &widgetInfo = mWidgetInfos.at(widget);
	widgetInfo.UserMovable = userMovable;

	if (mAllowUserArrangement)
		widgetInfo.Compartment->SetAllowUserMovement(widgetInfo.UserMovable);
}

vec<bool, 3> Container::GetWidgetUserResizableDimensions(const shared_ptr<Widget> &widget) const
{
	return mWidgetInfos.at(widget).UserResizableDimensions;
}

void Container::SetWidgetUserResizableDimensions(const shared_ptr<Widget> &widget, const vec<bool, 3> &userResiszableDimensions)
{
	auto &widgetInfo = mWidgetInfos.at(widget);
	widgetInfo.UserResizableDimensions = userResiszableDimensions;

	if (mAllowUserArrangement)
		widgetInfo.Compartment->SetUserResizableDimensions(widgetInfo.UserResizableDimensions);
}

void Container::UpdateCompartment(const shared_ptr<Widget> &widget, const shared_ptr<Compartment> &compartment)
{
	if (mAllowUserArrangement)
	{
		auto &widgetInfo = mWidgetInfos.at(widget);

		compartment->SetFenceVisible(true);
		compartment->SetAllowUserMovement(widgetInfo.UserMovable);
		compartment->SetUserResizableDimensions(widgetInfo.UserResizableDimensions);
	}
	else
	{
		compartment->SetFenceVisible(false);
		compartment->SetAllowUserMovement(false);
		compartment->SetUserResizableDimensions(false, false, false);
	}
}

void Container::OnCompartmentMoved(const shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose)
{
	if (oldPose != newPose)
	{
		const auto size = GetCompartment(widget)->GetSize();
		Box oldBox(oldPose, size);
		Box newBox(newPose, size);

		HandleWidgetMovedOrResized(widget, oldBox, newBox);
	}
}

void Container::OnCompartmentResized(const shared_ptr<Widget> &widget, const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	if (oldSize != newSize)
	{
		const auto pose = widget->GetPose();
		Box oldBox(pose, oldSize);
		Box newBox(pose, newSize);

		HandleWidgetMovedOrResized(widget, oldBox, newBox);
	}
}

void Container::OnCompartmentSizeSpecsChanged(const shared_ptr<Widget> &widget, const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs)
{
	if (oldSizeSpecs != newSizeSpecs)
		HandleWidgetSizeSpecsChanged(widget, oldSizeSpecs, newSizeSpecs);
}

void Container::OnCompartmentIsAutoSizedChanged(const shared_ptr<Widget> &widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	HandleWidgetIsAutoSizedChanged(widget, oldIsAutoSized, newIsAutoSized);
}

void Container::OnCompartmentGrabbedChanged(const shared_ptr<Widget> &widget, bool grabbed)
{
	if (grabbed)
		HandleWidgetGrabbed(widget);
	else
		HandleWidgetReleased(widget);
}
