#include "Container.hpp"

#include "Unicorn/Xr/detail/Theme.hpp"
#include "Unicorn/Xr/Parts/Cube.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Layouts;

Container::Container() :
	mAllowUserArrangement(false),
	mDebugCube(AddChild(yield_shared(new Xr::Parts::Cube())))
{
	mDebugCube->SetVisible(false);
}

Container::WidgetInfo::WidgetInfo(Container &container, const shared_ptr<Widget> &inner, size_t index) :
	Index(index),
	Compartment(container.AddChild(container.CreateCompartment(inner)))
{
	CompartmentGrabbedChanged =
		Compartment->AddGrabbedChangedHandler
		(
			[this, &container](auto &&grabbed)
			{
				container.HandleCompartmentGrabbedChanged(Compartment, grabbed);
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

void Container::SetIndexOfWidget(const std::shared_ptr<Widget> &widget, size_t index)
{
	size_t index0 = mWidgetInfos.at(widget).Index;
	size_t index1 = index;

	mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index0);
	mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index1, widget);

	for (size_t i = min(index0, index1); i <= max(index0, index1); ++i)
		mWidgetInfos.at(mWidgetsIndexed[i]).Index = i;
}

void Container::AddWidgetImpl(shared_ptr<Widget> widget)
{
	AddWidgetImpl(widget, mWidgetsIndexed.size());
}

void Container::AddWidgetImpl(shared_ptr<Widget> widget, size_t index)
{
	if (!mWidgetInfos.count(widget))
	{
		AddChild(widget);

		auto fixStart = mWidgetsIndexed.insert(mWidgetsIndexed.begin() + index, widget) + 1;

		for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
			++mWidgetInfos.at(*fixItr).Index;

		mWidgetInfos.emplace
		(
			piecewise_construct,
			make_tuple(widget),
			tuple<Container&, const shared_ptr<Widget>&, size_t>(*this, widget, index)
		);

		const auto &widgetInfo = mWidgetInfos.at(widget);

		widgetInfo.Compartment->SetFenceVisible(mAllowUserArrangement);
		widgetInfo.Compartment->SetAllowUserMovement(mAllowUserArrangement && mLayout->GetAllowUserMovement());
		widgetInfo.Compartment->SetAllowUserResizing(mAllowUserArrangement && mLayout->GetAllowUserResizing());

		const auto &arrangement = mLayout->ArrangeAdded(static_pointer_cast<Container>(shared_from_this()), widget);
		Arrange(arrangement);

		mWidgetAdded(widget);
	}
}

bool Container::RemoveWidget(shared_ptr<Widget> widget)
{
	if (mWidgetInfos.count(widget))
	{
		// Unindex the Widget and Reindex the Ones After

		size_t index = mWidgetInfos.at(widget).Index;
		auto fixStart = mWidgetsIndexed.erase(mWidgetsIndexed.begin() + index);

		for (auto fixItr = fixStart; fixItr != mWidgetsIndexed.end(); ++fixItr)
			--mWidgetInfos.at(*fixItr).Index;

		// Rearrange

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
	bool allowUserResizing = mAllowUserArrangement && mLayout->GetAllowUserResizing();

	for (auto &&widgetInfoPair : mWidgetInfos)
	{
		widgetInfoPair.second.Compartment->SetFenceVisible(mAllowUserArrangement);
		widgetInfoPair.second.Compartment->SetAllowUserMovement(allowUserMovement);
		widgetInfoPair.second.Compartment->SetAllowUserResizing(allowUserResizing);
	}
}

vec<double, 3> Container::GetWidgetArrangementSize(const shared_ptr<Widget> widget)
{
	return widget->GetSize() + GetTheme()->GetInnerMargin() * vec<double, 3>{{2, 2, 2}};
}

void Container::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	const auto &arrangement = mLayout->ArrangeAll(static_pointer_cast<Container>(shared_from_this()));
	Arrange(arrangement);
}

void Container::HandleThemeChanged()
{
	for (auto &&widgetInfoPair : mWidgetInfos)
	{
		const auto &theme = GetTheme();
		const auto &widget = widgetInfoPair.first;
		const auto &compartment = widgetInfoPair.second.Compartment;

		widget->SetSize
		(
			compartment->GetSize()
			- theme->GetFenceCornerThickness() * vec<double, 3>{{1, 1, 1}}
			- theme->GetInnerMargin() * vec<double, 3>{{2, 2, 2}}
		);
	}

	const auto &arrangement = mLayout->ArrangeAll(static_pointer_cast<Container>(shared_from_this()));
	Arrange(arrangement);
}

shared_ptr<const Layout> Container::GetLayout() const
{
	return mLayout;
}

void Container::SetLayout(shared_ptr<Layout> layout)
{
	auto oldLayout = exchange(mLayout, layout);

	if (mAllowUserArrangement)
	{
		bool allowUserMovement = mLayout->GetAllowUserMovement();
		bool allowUserResizing = mLayout->GetAllowUserResizing();

		for (auto &&widgetInfoPair : mWidgetInfos)
		{
			widgetInfoPair.second.Compartment->SetAllowUserMovement(allowUserMovement);
			widgetInfoPair.second.Compartment->SetAllowUserResizing(allowUserResizing);
		}
	}

	const auto &arrangement = mLayout->ArrangeAll(static_pointer_cast<Container>(shared_from_this()));
	Arrange(arrangement);

	mLayoutChanged(oldLayout, layout);
}

void Container::Arrange(const Layout::Arrangement &arrangement)
{
	const auto &theme = GetTheme();

	bool setCube = false;

	for (auto &&widgetAndBox : arrangement)
	{
		const auto &widget = widgetAndBox.first;
		const auto &compartment = GetCompartment(widget);

		if (!compartment->GetGrabbed())
		{
			if (!(compartment->GetGrabbed() && mLayout->GetAllowUserMovement()))
				widget->SetPose(widgetAndBox.second.Box.Pose);

			if (!(compartment->GetGrabbed() && mLayout->GetAllowUserResizing()))
				widget->SetSize(widgetAndBox.second.Box.Size - theme->GetInnerMargin() * vec<double, 3>{{2, 2, 2}});
		}
		else
		{
			setCube = true;
			mDebugCube->SetPose(widgetAndBox.second.Box.Pose);
			mDebugCube->SetSize(widgetAndBox.second.Box.Size);
			//mDebugCube->SetVisible(true);
		}
	}

	if (!setCube)
		mDebugCube->SetVisible(false);
}

void Container::HandleCompartmentGrabbedChanged(const shared_ptr<Compartment> &compartment, bool grabbed)
{
	if (!grabbed)
	{
		auto &&movedWidget = compartment->GetInnerWidget();

		const auto &moveArrangement = mLayout->ArrangeMoved(static_pointer_cast<Container>(shared_from_this()), movedWidget);

		if (moveArrangement.count(movedWidget) != 0)
			SetIndexOfWidget(movedWidget, moveArrangement.at(movedWidget).Index);
	}

	const auto &arrangement = mLayout->ArrangeAll(static_pointer_cast<Container>(shared_from_this()));
	Arrange(arrangement);
}

void Container::HandleCompartmentMoved()
{
	const auto &arrangement = mLayout->ArrangeAll(static_pointer_cast<Container>(shared_from_this()));
	Arrange(arrangement);
}
