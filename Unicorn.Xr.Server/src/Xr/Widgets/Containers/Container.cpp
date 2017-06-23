#include "Container.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Layouts;

Container::Container() :
	mAllowUserArrangement(false)
{
}

Container::WidgetInfo::WidgetInfo(Container &container, const shared_ptr<Widget> &inner) :
	Compartment(container.AddChild(yield_shared(new class Compartment(inner))))
{
	CompartmentGrabbedChanged =
		Compartment->AddGrabbedChangedHandler
		(
			[&container](auto &&grabbed)
			{
				container.HandleCompartmentGrabbedChanged(grabbed);
			}
		);

	CompartmentPoseChangedConnection =
		Compartment->AddPoseChangedHandler
		(
			[this, &container](auto &&, auto &&)
			{
				if (Compartment->GetGrabbed())
					container.HandleCompartmentMoved();
			}
		);
}

void Container::AddWidgetImpl(shared_ptr<Widget> widget)
{
	if (!mWidgetInfos.count(widget))
	{
		AddChild(widget);

		mWidgetInfos.emplace
		(
			piecewise_construct,
			make_tuple(widget),
			tuple<Container&, const shared_ptr<Widget>&>(*this, widget)
		);

		const auto &widgetInfo = mWidgetInfos.at(widget);

		widgetInfo.Compartment->SetFenceVisible(mAllowUserArrangement);
		widgetInfo.Compartment->SetAllowUserMovement(mAllowUserArrangement && mLayout->GetAllowUserMovement());

		const auto &arrangement = mLayout->ArrangeAdded(static_pointer_cast<Container>(shared_from_this()), widget);
		Arrange(arrangement);

		mWidgetAdded(widget);
	}
}

bool Container::RemoveWidget(shared_ptr<Widget> widget)
{
	if (mWidgetInfos.count(widget))
	{
		const auto &arrangement = mLayout->ArrangeRemoved(static_pointer_cast<Container>(shared_from_this()), widget);
		Arrange(arrangement);

		mWidgetInfos.erase(widget);
		RemoveChild(widget);
		mWidgetRemoved(widget);
		return true;
	}
	else
		return false;
}

shared_ptr<Compartment> Container::GetCompartment(shared_ptr<Widget> widget)
{
	return mWidgetInfos.at(widget).Compartment;
}

bool Container::GetAllowUserArrangement() const
{
	return mAllowUserArrangement;
}

void Container::SetAllowUserArrangement(bool allowUserArrangement)
{
	mAllowUserArrangement = allowUserArrangement;

	bool allowUserMovement = mAllowUserArrangement && mLayout->GetAllowUserMovement();

	for (auto &&widgetInfoPair : mWidgetInfos)
	{
		widgetInfoPair.second.Compartment->SetFenceVisible(mAllowUserArrangement);
		widgetInfoPair.second.Compartment->SetAllowUserMovement(allowUserMovement);
	}
}

shared_ptr<const Layout> Container::GetLayout() const
{
	return mLayout;
}

void Container::SetLayout(shared_ptr<Layout> layout)
{
	auto oldLayout = exchange(mLayout, layout);

	const auto &arrangement = mLayout->ArrangeAll(static_pointer_cast<Container>(shared_from_this()));
	Arrange(arrangement);

	mLayoutChanged(oldLayout, layout);
}

void Container::Arrange(const Layout::Arrangement &arrangement)
{
	for (auto &&widgetAndBox : arrangement)
	{
		const auto &widget = widgetAndBox.first;
		const auto &compartment = GetCompartment(widget);

		if (!compartment->GetGrabbed())
		{
			widget->SetPose(widgetAndBox.second.Pose);
			widget->SetSize(widgetAndBox.second.Size - Compartment::InnerMargin * vec<double, 3>{{2, 2, 2}});
		}
	}
}

void Container::HandleCompartmentGrabbedChanged(bool grabbed)
{
	if (!grabbed)
		mLayout->GetAllowUserMovement();

	const auto &arrangement = mLayout->ArrangeAll(static_pointer_cast<Container>(shared_from_this()));
	Arrange(arrangement);
}

void Container::HandleCompartmentMoved()
{
	const auto &arrangement = mLayout->ArrangeAll(static_pointer_cast<Container>(shared_from_this()));
	Arrange(arrangement);
}
