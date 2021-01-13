#include "FilledContainer.hpp"

#include "Unicorn/Xr/Widgets/Compartment.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

inline FilledContainer::WidgetInfo::WidgetInfo(enum SizeMode sizeMode) :
	SizeMode(sizeMode)
{
}

FilledContainer::FilledContainer() :
	FilledContainer("Filled Container")
{
}

FilledContainer::FilledContainer(utf8 name) :
	Container(move(name))
{
	UpdateSizeConstraints();
}

FilledContainer::FilledContainer(Widget *widget) :
	FilledContainer("Filled Container of " + widget->GetName())
{
	AddWidget(widget);
}

FilledContainer::FilledContainer(unique_ptr<Widget> widget) :
	FilledContainer("Filled Container of " + widget->GetName())
{
	AddWidget(move(widget));
}

FilledContainer::~FilledContainer()
{
}

void FilledContainer::AddWidgetImpl(Widget *widget)
{
	if (widget->GetIsAutoSized())
		AddWidgetImpl(widget, SizeMode::Maximized);
	else
		AddWidgetImpl(widget, SizeMode::Manual);
}

void FilledContainer::AddWidgetImpl(const shared_ptr<Widget> &widget)
{
	if (widget->GetIsAutoSized())
		AddWidgetImpl(widget, SizeMode::Maximized);
	else
		AddWidgetImpl(widget, SizeMode::Manual);
}

void FilledContainer::AddWidgetImpl(Widget *widget, SizeMode mode)
{
	if (!widget->GetIsAutoSized() and (mode != SizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	mWidgetInfos.emplace(widget, WidgetInfo(mode));
	AddWidgetInternal(widget);

	SetArrangementPose(widget, Pose());

	UpdateWidgetRules(widget);
	UpdateWidgetSize(widget);
	UpdateSizeConstraints();
}

void FilledContainer::AddWidgetImpl(const shared_ptr<Widget> &widget, SizeMode mode)
{
	if (!widget->GetIsAutoSized() and (mode != SizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	mWidgetInfos.emplace(widget.get(), WidgetInfo(mode));
	AddWidgetInternal(widget);

	SetArrangementPose(widget.get(), Pose());

	UpdateWidgetRules(widget.get());
	UpdateWidgetSize(widget.get());
	UpdateSizeConstraints();
}

void FilledContainer::RemoveWidget(Widget *widget)
{
	RemoveWidgetInternal(widget);
	mWidgetInfos.erase(widget);

	UpdateSizeConstraints();
}

FilledContainer::SizeMode FilledContainer::GetWidgetSizeMode(Widget *widget) const
{
	return mWidgetInfos.at(widget).SizeMode;
}

namespace
{
	bool is_defined(FilledContainer::SizeMode obj)
	{
		switch (obj)
		{
			case FilledContainer::SizeMode::Preferred:
			case FilledContainer::SizeMode::Maximized:
			case FilledContainer::SizeMode::Manual:
				return true;
		}

		return false;
	}
}

void FilledContainer::SetWidgetSizeMode(Widget *widget, SizeMode sizeMode)
{
	if (sizeMode != SizeMode::Manual and widget->GetIsAutoSized())
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	if (!is_defined(sizeMode))
		throw invalid_argument("Invalid enum value.");

	mWidgetInfos.at(widget).SizeMode = sizeMode;
	UpdateWidgetSize(widget);
}

void FilledContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	for (auto &&widgetInfoPair : mWidgetInfos)
		UpdateWidgetSize(widgetInfoPair.first);
}

void FilledContainer::HandleArrangementBoxChanged(Widget *widget, const Box &oldArragementBox, const Box &newArrangementBox)
{
	UpdateSizeConstraints();
}

void FilledContainer::HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldArrangementSizeConstraints, const SizeConstraints &newArrangementSizeConstraints)
{
	UpdateSizeConstraints();
	UpdateWidgetSize(widget);
}

void FilledContainer::HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	if (!newIsAutoSized)
		SetWidgetSizeMode(widget, SizeMode::Manual);
}

void FilledContainer::HandleWidgetReleased(Widget *widget)
{
	// Widget should be immovable and non-resizable.
}

void FilledContainer::UpdateSizeConstraints()
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	SizeConstraints sizeConstraints;
	const auto &widgets = GetWidgets();

	sizeConstraints.Maximum = { infLength, infLength, infLength };

	for (auto &&widget : widgets)
	{
		const SizeMode widgetSizeMode = GetWidgetSizeMode(widget);

		switch (widgetSizeMode)
		{
			case SizeMode::Preferred:
			case SizeMode::Maximized:
			{
				const auto &widgetMinSize = GetMinimumArrangementSize(widget);
				const auto &widgetPrfSize = GetPreferredArrangementSize(widget);

				X(sizeConstraints.Minimum) = max(X(sizeConstraints.Minimum), X(widgetMinSize));
				Y(sizeConstraints.Minimum) = max(Y(sizeConstraints.Minimum), Y(widgetMinSize));
				Z(sizeConstraints.Minimum) = max(Z(sizeConstraints.Minimum), Z(widgetMinSize));

				X(sizeConstraints.Preferred) = max(X(sizeConstraints.Preferred), X(widgetPrfSize));
				Y(sizeConstraints.Preferred) = max(Y(sizeConstraints.Preferred), Y(widgetPrfSize));
				Z(sizeConstraints.Preferred) = max(Z(sizeConstraints.Preferred), Z(widgetPrfSize));
			}
				break;
			case SizeMode::Manual:
			{
				const auto &widgetSize = GetArrangementSize(widget);

				X(sizeConstraints.Minimum) = max(X(sizeConstraints.Minimum), X(widgetSize));
				Y(sizeConstraints.Minimum) = max(Y(sizeConstraints.Minimum), Y(widgetSize));
				Z(sizeConstraints.Minimum) = max(Z(sizeConstraints.Minimum), Z(widgetSize));

				X(sizeConstraints.Preferred) = max(X(sizeConstraints.Preferred), X(widgetSize));
				Y(sizeConstraints.Preferred) = max(Y(sizeConstraints.Preferred), Y(widgetSize));
				Z(sizeConstraints.Preferred) = max(Z(sizeConstraints.Preferred), Z(widgetSize));
			}
				break;
		}
	}

	SetSizeConstraints(sizeConstraints);
}

void FilledContainer::UpdateWidgetRules(Widget *widget)
{
	SetWidgetProgrammerMovable(widget, false);
	SetWidgetUserMovable(widget, false);
	SetWidgetUserResizableDimensions(widget, false, false, false);

	switch (GetWidgetSizeMode(widget))
	{
		case SizeMode::Preferred:
		case SizeMode::Maximized:
			SetWidgetProgrammerResizableDimensions(widget, false, false, false);
			return;
		case SizeMode::Manual:
			SetWidgetProgrammerResizableDimensions(widget, true, true, true);
			return;
	}

	throw invalid_argument("Internal Unicorn Error: Invalid enum value.");
}

void FilledContainer::UpdateWidgetSize(Widget *widget)
{
	switch (GetWidgetSizeMode(widget))
	{
		case SizeMode::Preferred:
			SetArrangementSize(widget, GetPreferredArrangementSize(widget));
			return;
		case SizeMode::Maximized:
			SetArrangementSize(widget, GetSize());
			return;
		case SizeMode::Manual:
			return;
	}

	throw invalid_argument("Internal Unicorn Error: Invalid enum value.");
}
