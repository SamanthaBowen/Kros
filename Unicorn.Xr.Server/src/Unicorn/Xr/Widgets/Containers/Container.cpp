#define BOOST_BIND_NO_PLACEHOLDERS

#include "Container.hpp"

#include "Unicorn/Xr/Sources/StorageSource.hpp"
#include "Unicorn/Xr/Sources/ThemeDefaultSource.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::adaptors;
using namespace boost::qvm;
using namespace boost::signals2;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::detail::Framing;
using namespace Unicorn::Xr::Widgets::Containers;

Container::WidgetInfo::WidgetInfo
(
	unique_ptr<class Compartment> &&compartment,
	scoped_connection compartmentPoseChangedConnection,
	scoped_connection compartmentSizeChangedConnection,
	scoped_connection compartmentGrabbedChangedConnection,
	scoped_connection compartmentSizeConstraintsChangedConnection,
	scoped_connection isAutoSizedChangedConnection
) :
	Compartment(move(compartment)),
	ProgrammerMovable(false),
	ProgrammerResizableDimensions({false, false, false}),
	UserMovable(false),
	UserResizableDimensions({false, false, false}),
	StyleUserArrangeableSwitch(Compartment->GetInnerWidget()->CreateStylePsuedoTagSwitch(StylePsuedoTag::UserArrangeable)),
	CompartmentPoseChangedConnection(move(compartmentPoseChangedConnection)),
	CompartmentSizeChangedConnection(move(compartmentSizeChangedConnection)),
	CompartmentGrabbedChangedConnection(move(compartmentGrabbedChangedConnection)),
	CompartmentSizeConstraintsChangedConnection(move(compartmentSizeConstraintsChangedConnection)),
	IsAutoSizedChangedConnection(move(isAutoSizedChangedConnection))
{
}

shared_ptr<Source<Layout::BoxThicknessSpec>> Container::CreateDefaultDefaultPaddingSource()
{
	return
		make_shared<ThemeDefaultSource<Layout::BoxThicknessSpec>>(this, &Theme::GetPadding);
}

shared_ptr<Source<Layout::BoxThicknessSpec>> Container::CreateDefaultDefaultMarginSource()
{
	return
		make_shared<ThemeDefaultSource<Layout::BoxThicknessSpec>>(this, &Theme::GetMargin);
}

Container::Container(utf8 name) :
	Widget(move(name)),
	mAllowUserArrangement(false),
	mDefaultPaddingSource
	(
		make_shared<WrapperSource<Layout::BoxThicknessSpec>>(CreateDefaultDefaultPaddingSource())
	),
	mDefaultMarginSource
	(
		make_shared<WrapperSource<Layout::BoxThicknessSpec>>(CreateDefaultDefaultMarginSource())
	),
	mDefaultFramePaddingSource
	(
		make_shared<WrapperSource<Layout::BoxThicknessSpec>>
		(
			make_shared<StorageSource<const Layout::BoxThicknessSpec>>(Length::from_value(0))
		)
	)
{
}

Container::~Container()
{
	// Since Widgets track their parent container, we need to remove the contained widgets before this stops being a Container.

	vector<Widget*> widgets;
	widgets.reserve(mWidgetInfos.size());

	for (const auto &widgetInfoPair : mWidgetInfos)
		widgets.push_back(widgetInfoPair.first);

	for (const auto widget : widgets)
		RemoveWidgetInternal(widget);
}

auto Container::GetWidgets() -> decltype(mWidgetInfos | map_keys)
{
	return mWidgetInfos | map_keys;
}

bool Container::ContainsWidget(Widget *widget)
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
		UpdateCompartment(pair.first, pair.second.Compartment.get());
}

Layout::BoxThicknessSpec Container::GetDefaultMargin() const
{
	return mDefaultMarginSource->GetValue();
}

void Container::SetDefaultMargin(const Layout::BoxThicknessSpec &defaultMargin)
{
	mDefaultMarginSource->SetValue(defaultMargin);
}

Layout::BoxThicknessSpec Container::GetDefaultPadding() const
{
	return mDefaultPaddingSource->GetValue();
}

void Container::SetDefaultPadding(const Layout::BoxThicknessSpec &defaultPadding)
{
	mDefaultPaddingSource->SetValue(defaultPadding);
}

Layout::BoxThicknessSpec Container::GetDefaultFramePadding() const
{
	return mDefaultFramePaddingSource->GetValue();
}

Compartment *Container::GetCompartment(Widget *widget)
{
	return mWidgetInfos.at(widget).Compartment.get();
}

Box Container::GetArrangementBox(Widget *widget) const
{
	const auto &compartment = mWidgetInfos.at(widget).Compartment;

	return Box(compartment->GetPose(), compartment->GetSize());
}

vec<Length, 3> Container::GetArrangementSize(Widget *widget) const
{
	return mWidgetInfos.at(widget).Compartment->GetSize();
}

vec<Length, 3> Container::GetArrangementSize(Widget *widget, const vec<Geometry::Length, 3> &hypotheticalSize) const
{
	return hypotheticalSize + mWidgetInfos.at(widget).Compartment->GetSizeDelta();
}

vec<Length, 3> Container::GetMinimumArrangementSize(Widget *widget) const
{
	return mWidgetInfos.at(widget).Compartment->GetMinimumSize();
}

vec<Length, 3> Container::GetPreferredArrangementSize(Widget *widget) const
{
	return mWidgetInfos.at(widget).Compartment->GetPreferredSize();
}

vec<Length, 3> Container::GetMaximumArrangementSize(Widget *widget) const
{
	return mWidgetInfos.at(widget).Compartment->GetMaximumSize();
}

void Container::SetArrangementBox(Widget *widget, const Box &box)
{
	SetArrangementPose(widget, box.Pose);
	SetArrangementSize(widget, box.Size);
}

void Container::SetArrangementBox(Widget *widget, const vec<Length, 3> &position, const vec<Length, 3> &size)
{
	SetArrangementBox(widget, Box(Pose(position), size));
}

void Container::SetArrangementPose(Widget *widget, const Pose &pose)
{
	widget->SetPoseInternal(Pose(pose.Position + GetCompartment(widget)->GetInnerPositionDelta(), pose.Orientation));
}

void Container::SetArrangementSize(Widget *widget, const vec<Length, 3> &size)
{
	widget->SetSizeInternal(size - GetCompartment(widget)->GetSizeDelta());
}

/*
void Container::SetArrangementSize(Widget *widget, optional<Length> width, optional<Length> height, optional<Length> depth)
{
	const auto sizeDelta = GetCompartment(widget)->GetSizeDelta();
	auto oldSize = widget->GetSize();

	auto widthVal = width ? *width - X(sizeDelta) : X(oldSize);
	auto heightVal = height ? *height - Y(sizeDelta) : Y(oldSize);
	auto depthVal = depth ? *depth - Z(sizeDelta) : Z(oldSize);

	widget->SetSizeInternal({ widthVal, heightVal, depthVal });
}
*/

void Container::AddWidgetInternal(Widget *widget)
{
	if (!mWidgetInfos.count(widget))
	{
		auto compartmentUp = CreateCompartment(widget);
		auto compartment = compartmentUp.get();

		mWidgetInfos.emplace
		(
			piecewise_construct,
			forward_as_tuple(widget),
			forward_as_tuple
			(
				move(compartmentUp),
				compartment->AddPoseChangedHandler(bind(&Container::OnCompartmentMoved, this, widget, _1, _2)),
				compartment->AddSizeChangedHandler(bind(&Container::OnCompartmentResized, this, widget, _1, _2)),
				compartment->AddGrabbedChangedHandler(bind(&Container::OnCompartmentGrabbedChanged, this, widget, _1)),
				compartment->AddSizeConstraintsChangedHandler(bind(&Container::OnCompartmentSizeConstraintsChanged, this, widget, _1, _2)),
				compartment->AddInnerIsAutoSizedChangedHandler(bind(&Container::OnCompartmentIsAutoSizedChanged, this, widget, _1, _2))
			)
		);

		AddChild(compartment);
		AddChild(widget);
		UpdateCompartment(widget, compartment);
		mWidgetAdded(widget);
	}
}

void Container::AddWidgetInternal(const shared_ptr<Widget> &widget)
{
	AddWidgetInternal(widget.get());
	AddChild(widget);
}

void Container::RemoveWidgetInternal(Widget *widget)
{
	if (mWidgetInfos.count(widget))
	{
		// Remove and delete the compartment first, since all the Widget-Compartment interactions are managed by Compartment.
		{
			auto compartment = move(mWidgetInfos.at(widget).Compartment);
			mWidgetInfos.erase(widget);

			RemoveChild(compartment);
		}

		RemoveChild(widget);

		// TODO: widget may have been deleted. If so, we should not be spreading around a pointer to it.
		// TODO: Ideally, if it's a shared_ptr, we should retrieve it and keep it alive until after this event is invoked.
		// TODO: RemoveChild could return a keep_alive_ptr that holds a shared_ptr, unique_ptr, or nothing. Maybe?
		mWidgetRemoved(widget);
	}
}

void Container::RemoveWidgetInternal(const shared_ptr<Widget> &widget)
{
	RemoveWidgetInternal(widget.get());
}

bool Container::GetWidgetProgrammerMovable(Widget *widget) const
{
	return mWidgetInfos.at(widget).ProgrammerMovable;
}

void Container::SetWidgetProgrammerMovable(Widget *widget, bool programmerMovable)
{
	mWidgetInfos.at(widget).ProgrammerMovable = programmerMovable;
}

vec<bool, 3> Container::GetWidgetProgrammerResizableDimensions(Widget *widget) const
{
	return mWidgetInfos.at(widget).ProgrammerResizableDimensions;
}

void Container::SetWidgetProgrammerResizableDimensions(Widget *widget, const vec<bool, 3> &programmerResiszableDimensions)
{
	mWidgetInfos.at(widget).ProgrammerResizableDimensions = programmerResiszableDimensions;
}

bool Container::GetWidgetUserMovable(Widget *widget) const
{
	return mWidgetInfos.at(widget).UserMovable;
}

void Container::SetWidgetUserMovable(Widget *widget, bool userMovable)
{
	auto &widgetInfo = mWidgetInfos.at(widget);
	widgetInfo.UserMovable = userMovable;

	if (mAllowUserArrangement)
		widgetInfo.Compartment->SetAllowUserMovement(widgetInfo.UserMovable);
}

vec<bool, 3> Container::GetWidgetUserResizableDimensions(Widget *widget) const
{
	return mWidgetInfos.at(widget).UserResizableDimensions;
}

void Container::SetWidgetUserResizableDimensions(Widget *widget, const vec<bool, 3> &userResiszableDimensions)
{
	auto &widgetInfo = mWidgetInfos.at(widget);
	widgetInfo.UserResizableDimensions = userResiszableDimensions;

	if (mAllowUserArrangement)
		widgetInfo.Compartment->SetUserResizableDimensions(widgetInfo.UserResizableDimensions);
}

unique_ptr<Compartment> Container::CreateCompartment(Widget *widget)
{
	return unique_ptr<Compartment>(new Compartment(this, widget));
}

void Container::UpdateCompartment(Widget *widget, Compartment *compartment)
{
	auto &widgetInfo = mWidgetInfos.at(widget);
	
	if (mAllowUserArrangement)
	{
		widgetInfo.StyleUserArrangeableSwitch.Set(true);
		compartment->SetAllowUserMovement(widgetInfo.UserMovable);
		compartment->SetUserResizableDimensions(widgetInfo.UserResizableDimensions);
	}
	else
	{
		widgetInfo.StyleUserArrangeableSwitch.Set(false);
		compartment->SetAllowUserMovement(false);
		compartment->SetUserResizableDimensions(false, false, false);
	}
}

void Container::OnCompartmentMoved(Widget *widget, const Pose &oldPose, const Pose &newPose)
{
	if (oldPose != newPose)
	{
		const auto size = GetCompartment(widget)->GetSize();
		Box oldBox(oldPose, size);
		Box newBox(newPose, size);

		HandleArrangementBoxChanged(widget, oldBox, newBox);
	}
}

void Container::OnCompartmentResized(Widget *widget, const Size &oldSize, const Size &newSize)
{
	if (oldSize != newSize)
	{
		const auto pose = GetCompartment(widget)->GetPose();
		Box oldBox(pose, oldSize);
		Box newBox(pose, newSize);

		HandleArrangementBoxChanged(widget, oldBox, newBox);
	}
}

void Container::OnCompartmentSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints)
{
	if (oldSizeConstraints != newSizeConstraints)
		HandleArrangementSizeConstraintsChanged(widget, oldSizeConstraints, newSizeConstraints);
}

void Container::OnCompartmentIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	HandleWidgetIsAutoSizedChanged(widget, oldIsAutoSized, newIsAutoSized);
}

void Container::OnCompartmentGrabbedChanged(Widget *widget, bool grabbed)
{
	if (grabbed)
		HandleWidgetGrabbed(widget);
	else
		HandleWidgetReleased(widget);
}
