#include "FilledSpace.hpp"

#include "Unicorn/Xr/Widgets/Compartment.hpp"
#include "Unicorn/Xr/Widgets/Containers/Space.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

inline FilledSpace::WidgetInfo::WidgetInfo(enum SizeMode sizeMode) :
	SizeMode(sizeMode)
{
}

FilledSpace::FilledSpace(const utf8 &name) :
	Space(name)
{
}

FilledSpace::~FilledSpace()
{
}

void FilledSpace::AddWidgetImpl(Widget *widget)
{
	if (widget->GetIsAutoSized())
		AddWidgetImpl(widget, SizeMode::Maximized);
	else
		AddWidgetImpl(widget, SizeMode::Manual);
}

void FilledSpace::AddWidgetImpl(const shared_ptr<Widget> &widget)
{
	if (widget->GetIsAutoSized())
		AddWidgetImpl(widget, SizeMode::Maximized);
	else
		AddWidgetImpl(widget, SizeMode::Manual);
}

void FilledSpace::AddWidgetImpl(Widget *widget, SizeMode mode)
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

void FilledSpace::AddWidgetImpl(const std::shared_ptr<Widget> &widget, SizeMode mode)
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

void FilledSpace::RemoveWidget(Widget *widget)
{
	RemoveWidgetInternal(widget);
	mWidgetInfos.erase(widget);

	UpdateSizeSpecs();
}

void FilledSpace::RemoveWidget(const shared_ptr<Widget> &widget)
{
	RemoveWidgetInternal(widget);
	mWidgetInfos.erase(widget);

	UpdateSizeSpecs();
}

FilledSpace::SizeMode FilledSpace::GetWidgetSizeMode(const shared_ptr<Widget> &widget) const
{
	return mWidgetInfos.at(widget).SizeMode;
}

namespace
{
	bool is_defined(FilledSpace::SizeMode obj)
	{
		switch (obj)
		{
			case FilledSpace::SizeMode::Maximized:
			case FilledSpace::SizeMode::Manual:
				return true;
		}

		return false;
	}
}

void FilledSpace::SetWidgetSizeMode(const shared_ptr<Widget> &widget, SizeMode sizeMode)
{
	if (sizeMode != SizeMode::Manual && widget->GetIsAutoSized())
		throw logic_error("Can not set non-Auto Sized Widget size mode to anything other than Manual.");

	if (!is_defined(sizeMode))
		throw invalid_argument("Invalid enum value.");

	mWidgetInfos.at(widget).SizeMode = sizeMode;
	UpdateWidgetSize(widget);
}

void FilledSpace::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	for (auto &&widgetInfoPair : mWidgetInfos)
		UpdateWidgetSize(widgetInfoPair.first);
}

void FilledSpace::HandleWidgetSizeSpecsChanged(const shared_ptr<Widget> &widget, const SizeSpecs &oldArrangementSizeSpecs, const SizeSpecs &newArrangementSizeSpecs)
{
	UpdateWidgetSize(widget);
}

void FilledSpace::HandleWidgetIsAutoSizedChanged(const shared_ptr<Widget> &widget, bool oldIsAutoSized, bool newIsAutoSized)
{
	if (!newIsAutoSized)
		SetWidgetSizeMode(widget, SizeMode::Manual);
}

void FilledSpace::HandleWidgetMovedOrResized(const shared_ptr<Widget> &widget, const Box &oldArragementBox, const Box &newArrangementBox)
{
	UpdateSizeSpecs();
}

void FilledSpace::HandleWidgetReleased(const shared_ptr<Widget> &widget)
{
	// Widget should be immovable and non-resizable.
}

void FilledSpace::UpdateSizeSpecs()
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

void FilledSpace::UpdateWidgetRules(const shared_ptr<Widget> &widget)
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

void FilledSpace::UpdateWidgetSize(const shared_ptr<Widget> &widget)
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
