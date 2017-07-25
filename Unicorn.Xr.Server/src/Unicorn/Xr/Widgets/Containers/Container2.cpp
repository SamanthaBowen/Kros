#define BOOST_BIND_NO_PLACEHOLDERS

#include "Container2.hpp"
#include "Unicorn/Xr/Widgets/Compartment.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::adaptors;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

Container2::Container2(const utf8 &name) :
	Widget(name),
	mAllowUserArrangement(true)
{
}

auto Container2::GetWidgets() -> decltype(mCompartmentsByWidget | map_keys)
{
	return mCompartmentsByWidget | map_keys;
}

bool Container2::GetAllowUserArrangement() const
{
	return mAllowUserArrangement;
}

void Container2::SetAllowUserArrangement(bool allowUserArrangement)
{
	mAllowUserArrangement = allowUserArrangement;

	for (auto &&pair : mCompartmentsByWidget)
		UpdateCompartment(pair.first, pair.second);
}

shared_ptr<Compartment> Container2::GetCompartment(const shared_ptr<Widget> &widget)
{
	return mCompartmentsByWidget.at(widget);
}

Box Container2::GetArrangementBox(const std::shared_ptr<Widget> &widget) const
{
	const auto &compartment = mCompartmentsByWidget.at(widget);

	return Box(widget->GetPose(), compartment->GetSize() - compartment->GetMarginSizeDelta());
}

vec<double, 3> Container2::GetArrangementSize(const std::shared_ptr<Widget> &widget) const
{
	const auto &compartment = mCompartmentsByWidget.at(widget);

	return compartment->GetSize() - compartment->GetMarginSizeDelta();
}

void Container2::SetArrangementBox(const shared_ptr<Widget> &widget, const Box &box)
{
	widget->SetPose(box.Pose);
	SetArrangementSize(widget, box.Size);
}

void Container2::SetArrangementSize(const shared_ptr<Widget> &widget, const vec<double, 3> &size)
{
	widget->SetSize(size - mCompartmentsByWidget.at(widget)->GetPaddingSizeDelta());
}

void Container2::AddWidgetInternal(const shared_ptr<Widget> &widget)
{
	if (!mCompartmentsByWidget.count(widget))
	{
		auto compartment = AddChild(CreateCompartment(widget));

		compartment->AddPoseChangedHandler(bind(&Container2::OnCompartmentMoved, this, widget, _1, _2));
		compartment->AddSizeChangedHandler(bind(&Container2::OnCompartmentResized, this, widget, _1, _2));
		compartment->AddGrabbedChangedHandler(bind(&Container2::OnCompartmentGrabbedChanged, this, widget, _1));

		mCompartmentsByWidget.emplace
		(
			piecewise_construct,
			forward_as_tuple(widget),
			forward_as_tuple(compartment)
		);

		AddChild(widget);
		UpdateCompartment(widget, compartment);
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

void Container2::OnCompartmentResized(const shared_ptr<Widget> &widget, const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	HandleCompartmentResized(widget, oldSize, newSize);
}

void Container2::OnCompartmentGrabbedChanged(const shared_ptr<Widget> &widget, bool grabbed)
{
	if (grabbed)
		HandleCompartmentGrabbed(widget);
	else
		HandleCompartmentReleased(widget);
}
