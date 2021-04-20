#define BOOST_BIND_NO_PLACEHOLDERS

#include "Container.hpp"

#include "Kros/XrUi/Sources/StorageSource.hpp"
#include "Kros/XrUi/Sources/ThemeDefaultSource.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::adaptors;
using namespace boost::qvm;
using namespace boost::signals2;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::detail::Framing;
using namespace Kros::XrUi::Widgets::Containers;

Container::WidgetInfo::WidgetInfo
(
	Widget *widget,
	scoped_connection widgetIsPresentedEffectiveChangedConnection,
	scoped_connection widgetArrangementBoxChangedConnection,
	scoped_connection widgetIsDraggedChangedConnection,
	scoped_connection widgetArrangementSizeConstraintsChangedConnection,
	scoped_connection arrangementSizeSemiresolvedChangedConnection
) :
	ProgrammerMovable(false),
	UserMovable(false),
	StyleUserArrangeableSwitch(widget->CreateStylePseudoTagSwitch(StylePseudoTag::UserArrangeable)),
	WidgetIsPresentedEffectiveChangedConnection(move(widgetIsPresentedEffectiveChangedConnection)),
	WidgetArrangementBoxChangedConnection(move(widgetArrangementBoxChangedConnection)),
	WidgetIsDraggedChangedConnection(move(widgetIsDraggedChangedConnection)),
	WidgetArrangementSizeConstraintsChangedConnection(move(widgetArrangementSizeConstraintsChangedConnection)),
	ArrangementSizeSemiresolvedChangedConnection(move(arrangementSizeSemiresolvedChangedConnection))
{
}

Container::Container(utf8 name) :
	Widget(move(name)),
	mAllowUserArrangement(false)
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

size_t Container::GetWidgetCount()
{
	return mWidgetInfos.size();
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
		UpdateCompartment(pair.first);
}

Box Container::GetArrangementBox(Widget *widget) const
{
	return widget->GetArrangementBox();
}

Pose Container::GetArrangementPose(Widget *widget) const
{
	return widget->GetArrangementPose();
}

vec<Length, 3> Container::GetArrangementSize(const Widget *widget) const
{
	return widget->GetArrangementSize();
}

void Container::SetArrangementBox(Widget *widget, const Box &box)
{
	widget->SetArrangementBoxInternal(box);
}

void Container::SetArrangementBox(Widget *widget, const Pose &pose, const vec<Length, 3> &size)
{
	SetArrangementBox(widget, Box(pose, size));
}

void Container::SetArrangementBox(Widget *widget, const vec<Length, 3> &position, const vec<Length, 3> &size)
{
	SetArrangementBox(widget, Box(Pose(position), size));
}

void Container::SetArrangementPose(Widget *widget, const Pose &pose)
{
	SetArrangementBox(widget, pose, widget->GetArrangementSize());
}

void Container::SetArrangementSize(Widget *widget, const vec<Length, 3> &size)
{
	SetArrangementBox(widget, widget->GetArrangementPose(), size);
}

void Container::AddWidgetInternal(Widget *widget)
{
	if (!mWidgetInfos.count(widget))
	{
		mWidgetInfos.emplace
		(
			piecewise_construct,
			forward_as_tuple(widget),
			forward_as_tuple
			(
				widget,
				widget->AddEffectiveIsPresentedChangedHandler(bind(&Container::OnWidgetEffectiveIsPresentedChanged, this, widget, _1, _2)),
				widget->AddArrangementBoxChangedHandler(bind(&Container::HandleArrangementBoxChanged, this, widget, _1, _2)),
				widget->AddIsBeingDraggedChangedHandler(bind(&Container::OnWidgetIsBeingDraggedChanged, this, widget, _1)),
				widget->AddArrangementSizeConstraintsChangedHandler(bind(&Container::OnWidgetArrangementSizeConstraintsChanged, this, widget, _1, _2)),
				widget->AddSemiresolvedArrangementSizeChangedHandler(bind(&Container::OnArrangementSemiresolvedSizeChanged, this, widget, _1, _2))
			)
		);

		AddChild(widget);
		UpdateCompartment(widget);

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
		mWidgetInfos.erase(widget);
		UpdateCompartment(widget);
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

void Container::RemoveAllWidgets()
{
	vector<Widget *> widgets;

	for (const auto &widgetInfoPair : mWidgetInfos)
		widgets.push_back(widgetInfoPair.first);

	for (const auto widget : widgets)
		RemoveWidget(widget);
}

bool Container::GetWidgetProgrammerMovable(Widget *widget) const
{
	return mWidgetInfos.at(widget).ProgrammerMovable;
}

void Container::SetWidgetProgrammerMovable(Widget *widget, bool programmerMovable)
{
	mWidgetInfos.at(widget).ProgrammerMovable = programmerMovable;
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
		widget->mCompartment.SetAllowUserMovement(widgetInfo.UserMovable);
}

void Container::UpdateCompartment(Widget *widget)
{
	if (mWidgetInfos.count(widget))
	{
		auto &widgetInfo = mWidgetInfos.at(widget);
		
		if (mAllowUserArrangement)
		{
			widgetInfo.StyleUserArrangeableSwitch.Set(true);
			widget->mCompartment.SetAllowUserMovement(widgetInfo.UserMovable);
		}
		else
		{
			widgetInfo.StyleUserArrangeableSwitch.Set(false);
			widget->mCompartment.SetAllowUserMovement(false);
		}
	}
	else
		widget->mCompartment.SetAllowUserMovement(false);
}

void Container::OnWidgetEffectiveIsPresentedChanged(Widget *widget, bool oldIsPresented, bool newIsPresented)
{
	// TODO: Make Widget Arrangement Size and Size Constraints zero.
}

void Container::OnWidgetArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints)
{
	if (oldSizeConstraints != newSizeConstraints)
		HandleArrangementSizeConstraintsChanged(widget, oldSizeConstraints, newSizeConstraints);
}

void Container::OnArrangementSemiresolvedSizeChanged
(
	Widget *widget, const SizeSemiresolved &oldSemiresolvedSize, const SizeSemiresolved &newSemiresolvedSize
)
{
	if (oldSemiresolvedSize != newSemiresolvedSize)
		HandleArrangementSemiresolvedSizeChanged(widget, oldSemiresolvedSize, newSemiresolvedSize);
}

void Container::OnWidgetIsBeingDraggedChanged(Widget *widget, bool grabbed)
{
	if (grabbed)
		HandleWidgetGrabbed(widget);
	else
		HandleWidgetReleased(widget);
}
