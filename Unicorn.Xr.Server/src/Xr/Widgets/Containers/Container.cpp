#include "Container.hpp"

using namespace std;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Layouts;

Container::Container() :
	mAllowUserArrangement(true)
{
}

void Container::AddWidgetImpl(shared_ptr<Widget> widget)
{
	if (!mCellsByWidget.count(widget))
	{
		const auto &compartment = mCellsByWidget[widget] = AddChild(yield_shared(new Compartment(widget)));

		compartment->SetFenceVisible(mAllowUserArrangement);
		compartment->SetAllowUserMovement(mAllowUserArrangement && mLayout->GetAllowUserMovement());

		const auto &arrangement = mLayout->ArrangeAdded(static_pointer_cast<Container>(shared_from_this()), widget);
		Arrange(arrangement);

		mWidgetAdded(widget);
	}
}

bool Container::RemoveWidget(shared_ptr<Widget> widget)
{
	if (mCellsByWidget.count(widget))
	{
		const auto &arrangement = mLayout->ArrangeRemoved(static_pointer_cast<Container>(shared_from_this()), widget);
		Arrange(arrangement);

		mCellsByWidget.erase(widget);
		mWidgetRemoved(widget);
		return true;
	}
	else
		return false;
}

shared_ptr<Compartment> Container::GetCompartment(shared_ptr<Widget> widget)
{
	return mCellsByWidget[widget];
}

bool Container::GetAllowUserArrangement() const
{
	return mAllowUserArrangement;
}

void Container::SetAllowUserArrangement(bool allowUserArrangement)
{
	mAllowUserArrangement = allowUserArrangement;

	bool allowUserMovement = mAllowUserArrangement && mLayout->GetAllowUserMovement();

	for (auto &&widgetCompartmentPair : mCellsByWidget)
	{
		widgetCompartmentPair.second->SetFenceVisible(mAllowUserArrangement);
		widgetCompartmentPair.second->SetAllowUserMovement(allowUserMovement);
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
		GetCompartment(widgetAndBox.first)->SetPose(widgetAndBox.second.Pose);
		GetCompartment(widgetAndBox.first)->SetSize(widgetAndBox.second.Size);
	}
}
