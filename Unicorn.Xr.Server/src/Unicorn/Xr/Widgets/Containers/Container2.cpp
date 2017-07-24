#define BOOST_BIND_NO_PLACEHOLDERS

#include "Container2.hpp"
#include "Unicorn/Xr/Widgets/Compartment.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::adaptors;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

auto Container2::GetWidgets() -> decltype(mCompartmentsByWidget | map_keys)
{
	return mCompartmentsByWidget | map_keys;
}

shared_ptr<Compartment> Container2::GetCompartment(const shared_ptr<Widget> &widget)
{
	return mCompartmentsByWidget.at(widget);
}

vec<double, 3> Container2::GetArrangementSize(const std::shared_ptr<Widget> &widget) const
{
	const auto &compartment = mCompartmentsByWidget.at(widget);

	return compartment->GetSize() - compartment->GetMarginSizeDelta();
}

void Container2::SetArrangementBox(const shared_ptr<Widget> &widget, const Box &box)
{
	widget->SetPose(box.Pose);
	widget->SetSize(box.Size - mCompartmentsByWidget.at(widget)->GetPaddingSizeDelta());
}

bool Container2::GetAllowUserArrangement() const
{
	return mAllowUserArrangement;
}

void Container2::SetAllowUserArrangement(bool allowUserArrangement)
{
	mAllowUserArrangement = allowUserArrangement;

	for (auto &&pair : mCompartmentsByWidget)
		UpdateCompartment(pair.first);
}

void Container2::AddWidgetInternal(const shared_ptr<Widget> &widget)
{
	if (!mCompartmentsByWidget.count(widget))
	{
		auto compartment = AddChild(CreateCompartment(widget));

		compartment->AddPoseChangedHandler(bind(&Container2::OnCompartmentMoved, this, widget, _1, _2));
		compartment->AddGrabbedChangedHandler(bind(&Container2::OnCompartmentGrabbedChanged, this, widget, _1));

		mCompartmentsByWidget.emplace
		(
			piecewise_construct,
			forward_as_tuple(widget),
			forward_as_tuple(compartment)
		);

		mWidgetAdded(widget);
	}
}

void Container2::RemoveWidgetInternal(const shared_ptr<Widget> &widget)
{
	if (mCompartmentsByWidget.count(widget))
	{
		RemoveChild(mCompartmentsByWidget.at(widget));
		mCompartmentsByWidget.erase(widget);

		mWidgetRemoved(widget);
	}
}

void Container2::OnCompartmentMoved(const shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose)
{
	HandleCompartmentMoved(widget, oldPose, newPose);
}

void Container2::OnCompartmentGrabbedChanged(const shared_ptr<Widget> &widget, bool grabbed)
{
	if (grabbed)
		HandleCompartmentGrabbed(widget);
	else
		HandleCompartmentReleased(widget);
}
