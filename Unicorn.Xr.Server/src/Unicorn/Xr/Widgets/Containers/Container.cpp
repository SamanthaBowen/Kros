#define BOOST_BIND_NO_PLACEHOLDERS

#include "Container.hpp"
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

Container::Container(const utf8 &name) :
	Widget(name),
	mAllowUserArrangement(false)
{
}

auto Container::GetWidgets() -> decltype(mCompartmentsByWidget | map_keys)
{
	return mCompartmentsByWidget | map_keys;
}

bool Container::ContainsWidget(const std::shared_ptr<Widget> &widget)
{
	return (mCompartmentsByWidget.count(widget) > 0);
}

bool Container::GetAllowUserArrangement() const
{
	return mAllowUserArrangement;
}

void Container::SetAllowUserArrangement(bool allowUserArrangement)
{
	mAllowUserArrangement = allowUserArrangement;

	for (auto &&pair : mCompartmentsByWidget)
		UpdateCompartment(pair.first, pair.second);
}

shared_ptr<Compartment> Container::GetCompartment(const shared_ptr<Widget> &widget)
{
	return mCompartmentsByWidget.at(widget);
}

Box Container::GetArrangementBox(const std::shared_ptr<Widget> &widget) const
{
	const auto &compartment = mCompartmentsByWidget.at(widget);

	return Box(widget->GetPose(), compartment->GetSize() - compartment->GetMarginSizeDelta());
}

vec<double, 3> Container::GetArrangementSize(const std::shared_ptr<Widget> &widget) const
{
	const auto &compartment = mCompartmentsByWidget.at(widget);

	return compartment->GetSize() - compartment->GetMarginSizeDelta();
}

vec<double, 3> Container::GetMinimumArrangementSize(const shared_ptr<Widget> &widget) const
{
	const auto &compartment = mCompartmentsByWidget.at(widget);

	return widget->GetMinimumSize() + compartment->GetPaddingSizeDelta();
}

vec<double, 3> Container::GetPreferredArrangementSize(const shared_ptr<Widget> &widget) const
{
	const auto &compartment = mCompartmentsByWidget.at(widget);

	return widget->GetPreferredSize() + compartment->GetPaddingSizeDelta();
}

vec<double, 3> Container::GetMaximumArrangementSize(const shared_ptr<Widget> &widget) const
{
	const auto &compartment = mCompartmentsByWidget.at(widget);

	return widget->GetMaximumSize() + compartment->GetPaddingSizeDelta();
}

void Container::SetArrangementBox(const shared_ptr<Widget> &widget, const Box &box)
{
	widget->SetPose(box.Pose);
	SetArrangementSize(widget, box.Size);
}

void Container::SetArrangementBox(const shared_ptr<Widget> &widget, const vec<double, 3> &position, const vec<double, 3> &size)
{
	widget->SetPose(position);
	SetArrangementSize(widget, size);
}

void Container::SetArrangementSize(const shared_ptr<Widget> &widget, const vec<double, 3> &size)
{
	widget->SetSize(size - mCompartmentsByWidget.at(widget)->GetPaddingSizeDelta());
}

#include "Unicorn/Xr/Widgets/Features/ToggleButton.hpp"
#include "Unicorn/Xr/Widgets/Features/Label.hpp"
using Unicorn::Xr::Widgets::Features::Label;
using Unicorn::Xr::Widgets::Features::ToggleButton;

void Container::SetArrangementSize(const shared_ptr<Widget> &widget, optional<double> width, optional<double> height, optional<double> depth)
{
	if (mCompartmentsByWidget.count(widget) <= 0)
	{
		for (auto &&compartmentByWidget : mCompartmentsByWidget)
		{
			auto w = compartmentByWidget.first;

			if (auto label = dynamic_pointer_cast<Label>(w))
				cout << "Label:   " << w->GetName() << " \"" << label->GetValue() << "\"" << endl;
			else if (auto button = dynamic_pointer_cast<ToggleButton>(w))
			{
				auto faceWidget = button->GetFaceWidget();

				if (auto faceLabel = dynamic_pointer_cast<Label>(faceWidget))
					cout << "Button: " << w->GetName() << " \"" << faceLabel->GetValue() << "\"" << endl;
				else
					cout << "Button: " << w->GetName() << endl;
			}
			else
				cout << "Widget:  " << w->GetName() << endl;
		}
	}

	auto padding = mCompartmentsByWidget.at(widget)->GetPaddingSizeDelta();

	width = width ? make_optional(*width - X(padding)) : nullopt;
	height = height ? make_optional(*height - Y(padding)) : nullopt;
	depth = depth ? make_optional(*depth - Z(padding)) : nullopt;

	widget->SetSize(width, height, depth);
}

const boost::qvm::vec<bool, 3> &Container::GetAutoSizing(const shared_ptr<Widget> &widget)
{
	return widget->GetAutoSizing();
}

void Container::SetAutoSizing(const shared_ptr<Widget> &widget, const vec<bool, 3> &autoSizing)
{
	widget->SetAutoSizing(autoSizing);
}

void Container::AddWidgetInternal(const shared_ptr<Widget> &widget)
{
	if (!mCompartmentsByWidget.count(widget))
	{
		auto compartment = AddChild(CreateCompartment(widget));

		compartment->AddPoseChangedHandler(bind(&Container::OnCompartmentMoved, this, widget, _1, _2));
		compartment->AddSizeChangedHandler(bind(&Container::OnCompartmentResized, this, widget, _1, _2));
		compartment->AddGrabbedChangedHandler(bind(&Container::OnCompartmentGrabbedChanged, this, widget, _1));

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

void Container::RemoveWidgetInternal(const shared_ptr<Widget> &widget)
{
	if (mCompartmentsByWidget.count(widget))
	{
		RemoveChild(widget);
		RemoveChild(mCompartmentsByWidget.at(widget));
		mCompartmentsByWidget.erase(widget);
		widget->SetAutoSizing(true, true, true);

		mWidgetRemoved(widget);
	}
}

void Container::OnCompartmentMoved(const shared_ptr<Widget> &widget, const Pose &oldPose, const Pose &newPose)
{
	HandleCompartmentMoved(widget, oldPose, newPose);
}

void Container::OnCompartmentResized(const shared_ptr<Widget> &widget, const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	HandleCompartmentResized(widget, oldSize, newSize);
}

void Container::OnCompartmentGrabbedChanged(const shared_ptr<Widget> &widget, bool grabbed)
{
	if (grabbed)
		HandleCompartmentGrabbed(widget);
	else
		HandleCompartmentReleased(widget);
}
