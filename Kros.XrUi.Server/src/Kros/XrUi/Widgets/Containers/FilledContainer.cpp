#include "FilledContainer.hpp"

#include "Kros/XrUi/Widgets/Compartment.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;

FilledContainer::FilledContainer() :
	FilledContainer("Filled Container")
{
}

FilledContainer::FilledContainer(utf8 name) :
	Container(move(name))
{
	InvalidateLayoutConstraints();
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
	AddWidgetInternal(widget);

	SetArrangementPose(widget, Pose());

	UpdateWidgetRules(widget);
	InvalidateLayoutConstraints();
}

void FilledContainer::AddWidgetImpl(const shared_ptr<Widget> &widget)
{
	AddWidgetInternal(widget);

	SetArrangementPose(widget.get(), Pose());

	UpdateWidgetRules(widget.get());
	InvalidateLayoutConstraints();
}

void FilledContainer::RemoveWidget(Widget *widget)
{
	RemoveWidgetInternal(widget);
	InvalidateLayoutConstraints();
}

void FilledContainer::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	InvalidateLayout();
}

void FilledContainer::HandleArrangementSizeConstraintsChanged(Widget *widget, const SizeConstraints &oldArrangementSizeConstraints, const SizeConstraints &newArrangementSizeConstraints)
{
	InvalidateLayoutConstraints();
}

void FilledContainer::HandleArrangementSemiresolvedSizeChanged(Widget *widget, const SizeSemiresolved &oldSize, const SizeSemiresolved &newSize)
{
	InvalidateLayoutConstraints();
}

void FilledContainer::HandleWidgetReleased(Widget *widget)
{
	// Widget should be immovable and non-resizable.
}

void FilledContainer::UpdateWidgetRules(Widget *widget)
{
	SetWidgetProgrammerMovable(widget, false);
	SetWidgetUserMovable(widget, false);
}

void FilledContainer::InvalidateLayoutConstraints()
{
	UpdateLayoutConstraints();
	UpdateLayout();
}

void FilledContainer::InvalidateLayout()
{
	UpdateLayout();
}

void FilledContainer::UpdateLayoutConstraints()
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	SizeConstraints sizeConstraints;
	const auto &widgets = GetWidgets();

	sizeConstraints.Maximum = { infLength, infLength, infLength };

	X(mSizeAllocations).Reset();
	Y(mSizeAllocations).Reset();
	Z(mSizeAllocations).Reset();

	for (auto &&widget : widgets)
	{
		const auto widgetArrangementSizeMin = widget->GetMinimumResolvedArrangementSize();
		const auto widgetArrangementSizePreferred = widget->GetPreferredResolvedArrangementSize();
		const auto widgetArrangementSizeSemiresolved = widget->GetSemiresolvedArrangementSize();

		X(mSizeAllocations).Accumulate(X(widgetArrangementSizeSemiresolved));
		Y(mSizeAllocations).Accumulate(Y(widgetArrangementSizeSemiresolved));
		Z(mSizeAllocations).Accumulate(Z(widgetArrangementSizeSemiresolved));

		X(sizeConstraints.Minimum) = max(X(sizeConstraints.Minimum), X(widgetArrangementSizeMin));
		Y(sizeConstraints.Minimum) = max(Y(sizeConstraints.Minimum), Y(widgetArrangementSizeMin));
		Z(sizeConstraints.Minimum) = max(Z(sizeConstraints.Minimum), Z(widgetArrangementSizeMin));

		X(sizeConstraints.Preferred) = max(X(sizeConstraints.Preferred), X(widgetArrangementSizePreferred));
		Y(sizeConstraints.Preferred) = max(Y(sizeConstraints.Preferred), Y(widgetArrangementSizePreferred));
		Z(sizeConstraints.Preferred) = max(Z(sizeConstraints.Preferred), Z(widgetArrangementSizePreferred));
	}

	SetSizeConstraints(sizeConstraints);
}

void FilledContainer::UpdateLayout()
{
	const auto containerSize = GetSize();

	const vec<double, 3> containerRatios =
		{
			X(mSizeAllocations).GetContainerRatio(X(containerSize)),
			Y(mSizeAllocations).GetContainerRatio(Y(containerSize)),
			Z(mSizeAllocations).GetContainerRatio(Z(containerSize))
		};

	for (auto *const widget : GetWidgets())
	{
		SetArrangementSize
		(
			widget,
			widget->GetSemiresolvedArrangementSize().Resolve(containerSize, containerRatios)
		);
	}
}
