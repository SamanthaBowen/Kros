#include "FilledSpaceContainer.hpp"

#include "Unicorn/Xr/Widgets/Compartment.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

inline FilledSpaceContainer::WidgetInfo::WidgetInfo(enum SizeMode sizeMode) :
	SizeMode(sizeMode)
{
}

FilledSpaceContainer::FilledSpaceContainer(const utf8 &name) :
	SpaceContainer(name)
{
}

FilledSpaceContainer::~FilledSpaceContainer()
{
}

void FilledSpaceContainer::AddWidgetImpl(Widget *widget)
{
	if (widget->GetIsAutoSized())
		AddWidgetImpl(widget, SizeMode::Maximized);
	else
		AddWidgetImpl(widget, SizeMode::Manual);
}

void FilledSpaceContainer::AddWidgetImpl(const shared_ptr<Widget> &widget)
{
	if (widget->GetIsAutoSized())
		AddWidgetImpl(widget, SizeMode::Maximized);
	else
		AddWidgetImpl(widget, SizeMode::Manual);
}

void FilledSpaceContainer::AddWidgetImpl(Widget *widget, SizeMode mode)
{
	if (!widget->GetIsAutoSized() and (mode != SizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	mWidgetInfos.emplace(widget, WidgetInfo(mode));
	AddWidgetInternal(widget);

	SetArrangementPose(widget, Pose());

	UpdateWidgetRules(widget);
	UpdateWidgetSize(widget);
	UpdateSizeSpecs();
}

void FilledSpaceContainer::AddWidgetImpl(const std::shared_ptr<Widget> &widget, SizeMode mode)
{
	if (!widget->GetIsAutoSized() and (mode != SizeMode::Manual))
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	mWidgetInfos.emplace(widget.get(), WidgetInfo(mode));
	AddWidgetInternal(widget);

	SetArrangementPose(widget.get(), Pose());

	UpdateWidgetRules(widget.get());
	UpdateWidgetSize(widget.get());
	UpdateSizeSpecs();
}

void FilledSpaceContainer::RemoveWidget(Widget *widget)
{
	RemoveWidgetInternal(widget);
	mWidgetInfos.erase(widget);

	UpdateSizeSpecs();
}

FilledSpaceContainer::SizeMode FilledSpaceContainer::GetWidgetSizeMode(Widget *widget) const
{
	return mWidgetInfos.at(widget).SizeMode;
}

namespace
{
	bool is_defined(FilledSpaceContainer::SizeMode obj)
	{
		switch (obj)
		{
			case FilledSpaceContainer::SizeMode::Maximized:
			case FilledSpaceContainer::SizeMode::Manual:
				return true;
		}

		return false;
	}
}

void FilledSpaceContainer::SetWidgetSizeMode(Widget *widget, SizeMode sizeMode)
{
	if (sizeMode != SizeMode::Manual && widget->GetIsAutoSized())
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	if (!is_defined(sizeMode))
		throw invalid_argument("Invalid enum value.");

	mWidgetInfos.at(widget).SizeMode = sizeMode;
	UpdateWidgetSize(widget);
}

void FilledSpaceContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	for (auto &&widgetInfoPair : mWidgetInfos)
		UpdateWidgetSize(widgetInfoPair.first);
}

void FilledSpaceContainer::HandleWidgetSizeSpecsChanged(Widget *widget, const SizeSpecs &oldArrangementSizeSpecs, const SizeSpecs &newArrangementSizeSpecs)
{
	UpdateWidgetSize(widget);
}

void FilledSpaceContainer::HandleWidgetIsAutoSizedChanged(Widget *widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	if (!newIsAutoSized)
		SetWidgetSizeMode(widget, SizeMode::Manual);
}

void FilledSpaceContainer::HandleWidgetMovedOrResized(Widget *widget, const Box &oldArragementBox, const Box &newArrangementBox)
{
	UpdateSizeSpecs();
}

void FilledSpaceContainer::HandleWidgetReleased(Widget *widget)
{
	// Widget should be immovable and non-resizable.
}

void FilledSpaceContainer::UpdateSizeSpecs()
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	SizeSpecs sizeSpecs;
	const auto &widgets = GetWidgets();

	sizeSpecs.Maximum = { infLength, infLength, infLength };

	for (auto &&widget : widgets)
	{
		const SizeMode widgetSizeMode = GetWidgetSizeMode(widget);

		switch (widgetSizeMode)
		{
			case SizeMode::Maximized:
			{
				const auto &widgetMinSize = GetMinimumArrangementSize(widget);
				const auto &widgetPrfSize = GetPreferredArrangementSize(widget);

				X(sizeSpecs.Minimum) = max(X(sizeSpecs.Minimum), X(widgetMinSize));
				Y(sizeSpecs.Minimum) = max(Y(sizeSpecs.Minimum), Y(widgetMinSize));
				Z(sizeSpecs.Minimum) = max(Z(sizeSpecs.Minimum), Z(widgetMinSize));

				X(sizeSpecs.Preferred) = max(X(sizeSpecs.Preferred), X(widgetPrfSize));
				Y(sizeSpecs.Preferred) = max(Y(sizeSpecs.Preferred), Y(widgetPrfSize));
				Z(sizeSpecs.Preferred) = max(Z(sizeSpecs.Preferred), Z(widgetPrfSize));
			}
				break;
			case SizeMode::Manual:
			{
				const auto &widgetSize = GetArrangementSize(widget);

				X(sizeSpecs.Minimum) = max(X(sizeSpecs.Minimum), X(widgetSize));
				Y(sizeSpecs.Minimum) = max(Y(sizeSpecs.Minimum), Y(widgetSize));
				Z(sizeSpecs.Minimum) = max(Z(sizeSpecs.Minimum), Z(widgetSize));

				X(sizeSpecs.Preferred) = max(X(sizeSpecs.Preferred), X(widgetSize));
				Y(sizeSpecs.Preferred) = max(Y(sizeSpecs.Preferred), Y(widgetSize));
				Z(sizeSpecs.Preferred) = max(Z(sizeSpecs.Preferred), Z(widgetSize));
			}
				break;
		}
	}

	SetSizeSpecs(sizeSpecs);
}

void FilledSpaceContainer::UpdateWidgetRules(Widget *widget)
{
	SetWidgetProgrammerMovable(widget, false);
	SetWidgetUserMovable(widget, false);
	SetWidgetUserResizableDimensions(widget, false, false, false);

	switch (GetWidgetSizeMode(widget))
	{
		case SizeMode::Maximized:
			SetWidgetProgrammerResizableDimensions(widget, false, false, false);
			return;
		case SizeMode::Manual:
			SetWidgetProgrammerResizableDimensions(widget, true, true, true);
			return;
	}

	throw invalid_argument("Internal Unicorn Error: Invalid enum value.");
}

void FilledSpaceContainer::UpdateWidgetSize(Widget *widget)
{
	switch (GetWidgetSizeMode(widget))
	{
		case SizeMode::Maximized:
			SetArrangementSize(widget, GetSize());
			return;
		case SizeMode::Manual:
			return;
	}

	throw invalid_argument("Internal Unicorn Error: Invalid enum value.");
}
